# std/hex.inc — x86_64 fast lowercase hex encoding (GNU Assembler)
# Namespace prefix: std_ / STD_

.ifndef STD_HEX_INC
.equ STD_HEX_INC, 1

.equ STD_HEX_MASK, 0x0f

# SysV AMD64 body: rdi = const uint8_t *src, rsi = size_t len, rdx = uint8_t *dst
# Uses the default table from std_hex_rodata, or a table from std_hex_digits.
.macro std_hex_encode_body table=.Lstd_hex_table
    leaq    \table(%rip), %r8
    testq   %rsi, %rsi
    jz      2f
1:
    movzbq  (%rdi), %rax
    movq    %rax, %rcx
    shrq    $4, %rcx
    movb    (%r8,%rcx,1), %r9b
    movb    %r9b, (%rdx)
    andq    $STD_HEX_MASK, %rax
    movb    (%r8,%rax,1), %r9b
    movb    %r9b, 1(%rdx)
    incq    %rdi
    addq    $2, %rdx
    decq    %rsi
    jnz     1b
2:
.endm

.macro std_hex_digits table=.Lstd_hex_table
\table:
    .ascii "0123456789abcdef"
.endm

.macro std_hex_rodata
.section .rodata
    std_hex_digits
.endm

.endif
