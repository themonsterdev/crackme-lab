; chall_macos.asm — version Mach-O (macOS x86-64) avec main + libSystem
; Mot de passe : "milchdpi" (target + 0x05)

section .data
    target  db 0x68, 0x64, 0x67, 0x5e, 0x63, 0x5f, 0x6b, 0x64
    target_len equ $ - target

section .text
    global _start
    extern _printf
    extern _exit

_start:
    ; rdi = argc, rsi = argv
    cmp rdi, 2
    jne .nope

    mov rsi, [rsi + 8]      ; argv[1]
    xor rcx, rcx
    lea r8, [rel target]

.loop:
    cmp rcx, target_len
    je .ok

    mov al, [rsi + rcx]
    test al, al
    jz .nope

    sub al, 0x05
    cmp al, [r8 + rcx]
    jne .nope

    inc rcx
    jmp .loop

.ok:
    lea rdi, [rel ok_msg]
    xor eax, eax
    call _printf
    xor edi, edi
    call _exit

.nope:
    lea rdi, [rel no_msg]
    xor eax, eax
    call _printf
    mov edi, 1
    call _exit

section .data
    ok_msg  db "OK", 0x0a, 0
    no_msg  db "Nope", 0x0a, 0
