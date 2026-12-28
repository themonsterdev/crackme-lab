; chall.asm — vérification de mot de passe en assembleur x86-64
; Mot de passe : "asm_crack"
; Chaque caractère de l'entrée est décalé de -0x05 avant comparaison.
;
; Compilation :
;   nasm -f elf64 chall.asm -o chall.o
;   ld chall.o -o chall

section .data
    ; "asm_crack" + 0x05 par octet
    target  db 0x68, 0x64, 0x67, 0x5e, 0x63, 0x5f, 0x6b, 0x64
    target_len equ $ - target

    ok_msg  db "OK", 0x0a
    ok_len  equ $ - ok_msg

    no_msg  db "Nope", 0x0a
    no_len  equ $ - no_msg

section .text
    global _start

_start:
    ; argc dans [rsp], argv dans [rsp + 8]
    mov rax, [rsp]          ; argc
    cmp rax, 2
    jne .nope

    mov rsi, [rsp + 16]     ; argv[1]
    xor rcx, rcx            ; index

.loop:
    cmp rcx, target_len
    je .ok

    mov al, [rsi + rcx]     ; caractère de l'entrée
    test al, al
    jz .nope                ; fin de chaîne trop tôt

    sub al, 0x05            ; décalage
    cmp al, [target + rcx]
    jne .nope

    inc rcx
    jmp .loop

.ok:
    mov rax, 1              ; write
    mov rdi, 1
    mov rsi, ok_msg
    mov rdx, ok_len
    syscall

    mov rax, 60             ; exit(0)
    xor rdi, rdi
    syscall

.nope:
    mov rax, 1
    mov rdi, 1
    mov rsi, no_msg
    mov rdx, no_len
    syscall

    mov rax, 60             ; exit(1)
    mov rdi, 1
    syscall
