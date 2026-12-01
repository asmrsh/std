# std/hash.inc — x86_64 FNV-1a 64-bit hashing primitives (GNU Assembler)
# Namespace prefix: std_ / STD_

.ifndef STD_HASH_INC
.equ STD_HASH_INC, 1

.equ STD_FNV_OFFSET_LO, 0x84222325
.equ STD_FNV_OFFSET_HI, 0xcbf29ce4
.equ STD_FNV_PRIME_LO,  0x000001b3

# SysV AMD64 body: rdi = const uint8_t *ptr, rsi = size_t len -> rax = uint64_t hash
.macro std_fnv1a64_body
    movabsq $0xcbf29ce484222325, %rax
    movabsq $0x100000001b3, %r8
    testq   %rsi, %rsi
    jz      2f
1:
    movzbq  (%rdi), %rcx
    xorq    %rcx, %rax
    imulq   %r8, %rax
    incq    %rdi
    decq    %rsi
    jnz     1b
2:
.endm

.endif
