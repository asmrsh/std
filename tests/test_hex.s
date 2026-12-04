.include "std/hex.inc"
.include "std/syscall.inc"

std_hex_rodata
std_hex_digits .Lsecond_hex_table

.data
input: .byte 0, 0xab, 0xcd, 0xef
output: .zero 8

.text
.globl _start
_start:
    leaq  input(%rip), %rdi
    movl  $4, %esi
    leaq  output(%rip), %rdx
    std_hex_encode_body
    movabsq $0x6665646362613030, %rax
    cmpq  %rax, output(%rip)
    jne   .Lfail

    movq  $0, output(%rip)
    leaq  input(%rip), %rdi
    movl  $4, %esi
    leaq  output(%rip), %rdx
    std_hex_encode_body .Lsecond_hex_table
    movabsq $0x6665646362613030, %rax
    cmpq  %rax, output(%rip)
    jne   .Lfail
    std_exit $0
.Lfail:
    std_exit $1
