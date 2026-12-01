# asmr-std/hex.inc — x86_64 fast lowercase hex encoding (GNU Assembler)
# Namespace prefix: asmr_std_ / ASMR_STD_

.ifndef ASMR_STD_HEX_INC
.equ ASMR_STD_HEX_INC, 1

.equ ASMR_STD_HEX_MASK, 0x0f

# SysV AMD64 body: rdi = const uint8_t *src, rsi = size_t len, rdx = uint8_t *dst
# Requires `.Lasmr_std_hex_table` in .rodata (emitted by `asmr_std_hex_rodata`).
.macro asmr_std_hex_encode_body
    leaq    .Lasmr_std_hex_table(%rip), %r8
    testq   %rsi, %rsi
    jz      2f
1:
    movzbq  (%rdi), %rax
    movq    %rax, %rcx
    shrq    $4, %rcx
    movb    (%r8,%rcx,1), %r9b
    movb    %r9b, (%rdx)
    andq    $ASMR_STD_HEX_MASK, %rax
    movb    (%r8,%rax,1), %r9b
    movb    %r9b, 1(%rdx)
    incq    %rdi
    addq    $2, %rdx
    decq    %rsi
    jnz     1b
2:
.endm

.macro asmr_std_hex_rodata
.section .rodata
.Lasmr_std_hex_table:
    .ascii "0123456789abcdef"
.endm

.endif
