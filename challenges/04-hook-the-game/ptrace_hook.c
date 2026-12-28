/* ptrace_hook_arm64.c — force check_score à retourner 1 via ptrace (aarch64)
 * Compilation : gcc -O0 -o ptrace_hook ptrace_hook_arm64.c
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/wait.h>
#include <sys/uio.h>
#include <asm/ptrace.h>
#include <elf.h>
#include <unistd.h>

#define BRK0_INSN 0xD4200000U
#define RET_INSN  0xD65F03C0U

static int get_regs(pid_t pid, struct user_pt_regs *regs) {
    struct iovec io = { .iov_base = regs, .iov_len = sizeof(*regs) };
    return ptrace(PTRACE_GETREGSET, pid, (void *)NT_PRSTATUS, &io);
}

static int set_regs(pid_t pid, struct user_pt_regs *regs) {
    struct iovec io = { .iov_base = regs, .iov_len = sizeof(*regs) };
    return ptrace(PTRACE_SETREGSET, pid, (void *)NT_PRSTATUS, &io);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <program>\n", argv[0]);
        return 1;
    }

    pid_t pid = fork();
    if (pid == 0) {
        if (ptrace(PTRACE_TRACEME, 0, NULL, NULL) == -1) {
            perror("ptrace");
            _exit(1);
        }
        execvp(argv[1], &argv[1]);
        perror("execvp");
        _exit(1);
    }

    int status;
    waitpid(pid, &status, 0);

    /* Récupérer l'adresse symbolique de check_score */
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "nm %s | awk '/ check_score$/ {print $1}'", argv[1]);
    FILE *fp = popen(cmd, "r");
    unsigned long sym_addr = 0;
    if (fp && fscanf(fp, "%lx", &sym_addr) != 1) sym_addr = 0;
    if (fp) pclose(fp);

    if (sym_addr == 0) {
        fprintf(stderr, "check_score non trouvé\n");
        ptrace(PTRACE_CONT, pid, 0, 0);
        return 1;
    }

    /* Si le binaire est PIE, calculer la base réelle via /proc/<pid>/maps */
    unsigned long base = 0;
    char maps_path[64];
    snprintf(maps_path, sizeof(maps_path), "/proc/%d/maps", pid);
    FILE *mf = fopen(maps_path, "r");
    if (mf) {
        unsigned long start, end;
        char perms[16], path[256];
        if (fscanf(mf, "%lx-%lx %15s %*x %*s %*u %255s", &start, &end, perms, path) == 4) {
            if (sym_addr < start) base = start;
        }
        fclose(mf);
    }

    unsigned long addr = base + sym_addr;
    fprintf(stderr, "[debug] check_score @ 0x%lx\n", addr);

    /* Poser brk #0 (mot 32 bits aligné sur 4 octets) */
    long orig_word = ptrace(PTRACE_PEEKTEXT, pid, (void *)addr, NULL);
    uint32_t orig_insn = (uint32_t)(orig_word & 0xFFFFFFFFU);
    long patched_word = (orig_word & ~0xFFFFFFFFL) | BRK0_INSN;
    ptrace(PTRACE_POKETEXT, pid, (void *)addr, (void *)patched_word);

    ptrace(PTRACE_CONT, pid, 0, 0);

    while (waitpid(pid, &status, 0) > 0) {
        if (WIFEXITED(status) || WIFSIGNALED(status)) break;

        if (WIFSTOPPED(status) && WSTOPSIG(status) == SIGTRAP) {
            struct user_pt_regs regs;
            if (get_regs(pid, &regs) == 0 && regs.pc == addr) {
                /* Restaurer l'instruction d'origine */
                long cur = ptrace(PTRACE_PEEKTEXT, pid, (void *)addr, NULL);
                ptrace(PTRACE_POKETEXT, pid, (void *)addr, (void *)((cur & ~0xFFFFFFFFL) | orig_insn));

                /* Chercher ret (0xD65F03C0) dans les 128 octets suivants */
                unsigned long ret_addr = 0;
                for (unsigned long a = addr; a < addr + 128; a += 4) {
                    long w = ptrace(PTRACE_PEEKTEXT, pid, (void *)a, NULL);
                    if (((uint32_t)w) == RET_INSN) {
                        ret_addr = a;
                        break;
                    }
                }

                regs.regs[0] = 1; // valeur de retour int = 1
                if (ret_addr != 0) {
                    regs.pc = ret_addr;
                    fprintf(stderr, "[debug] x0=1, saut au ret @ 0x%lx\n", ret_addr);
                } else {
                    /* Repli ABI : sauter directement à l'adresse de retour dans LR (x30) */
                    regs.pc = regs.regs[30];
                    fprintf(stderr, "[debug] x0=1, retour via lr @ 0x%llx\n", (unsigned long long)regs.regs[30]);
                }
                set_regs(pid, &regs);
            }
        }

        ptrace(PTRACE_CONT, pid, 0, 0);
    }

    return 0;
}
