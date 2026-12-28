# Write-up — 02 Easy XOR

## Contexte

Binaire cible : `bin/02-easy-xor` (**ELF 64-bit PIE, x86-64**, non *stripped*, compilé dans le conteneur `linux/amd64`).  
Objectif : retrouver le mot de passe attendu par la boucle de vérification.

## Méthode

### 1. Désassemblage de `main`

```bash
objdump -dr bin/02-easy-xor | sed -n '/<main>:/,/^$/p'
```

Dans la boucle de comparaison, on repère le XOR avec la constante `0x42` (66), la récupération de `<target>` en RIP-relatif puis la comparaison octet par octet :

```asm
1215: 0f b6 00                     	movzbl	(%rax), %eax
1218: 83 f0 42                     	xorl	$0x42, %eax
121b: 89 c2                        	movl	%eax, %edx
121d: 48 8d 0d e4 0d 00 00         	leaq	0xde4(%rip), %rcx       # 0x2008 <target>
1224: 48 8b 45 f8                  	movq	-0x8(%rbp), %rax
1228: 48 01 c8                     	addq	%rcx, %rax
122b: 0f b6 00                     	movzbl	(%rax), %eax
122e: 38 c2                        	cmpb	%al, %dl
```

- `xorl $0x42, %eax` applique le XOR (`input[i] ^ 0x42`).
- `leaq 0xde4(%rip), %rcx # 0x2008 <target>` charge l’adresse du tableau attendu dans `.rodata`.
- `cmpb %al, %dl` compare l’octet XORé à `target[i]`.

### 2. Extraction de `target` dans `.rodata`

```bash
objdump -s -j .rodata ./bin/02-easy-xor
```

```text
./bin/02-easy-xor:	file format elf64-x86-64
Contents of section .rodata:
 2000 01000200 00000000 3a2d301d 31272130  ........:-0.1'!0
 2010 27365573 6167653a 20257320 3c706173  '6Usage: %s <pas
 2020 73776f72 643e0a00 4e6f7065 004f4b00  sword>..Nope.OK.
```

À l’adresse `0x2008` (`<target>`), les 10 octets attendus sont :
`3a 2d 30 1d 31 27 21 30 27 36`.

### 3. Décodage XOR

Comme le XOR est son propre inverse, on applique `^ 0x42` à chaque octet :

```bash
python3 - <<'EOF'
target = bytes.fromhex("3a2d301d 31272130 2736")
flag = bytes(b ^ 0x42 for b in target).decode()
print(flag)
EOF
```

Sortie :

```text
xor_secret
```

## Vérification

```bash
docker compose exec crackme bash -c "./bin/02-easy-xor xor_secret"
# OK
```

## Flag

```text
xor_secret
```

## Ce que j'ai appris

- Le XOR est son propre inverse : `a ^ k ^ k = a`.
- En x86-64 PIE, `leaq offset(%rip), %rcx` résout directement le symbole (`<target>` à `0x2008`).
- Sur Apple Silicon, forcer `platform: linux/amd64` dans Docker Compose permet de compiler et désassembler du x86-64 identique à la doc.
