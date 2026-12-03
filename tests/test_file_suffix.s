.include "std/io.inc"

.section .rodata
assembly: .asciz "src/start.s"
header:   .asciz "include/sys.inc"
backup:   .asciz "src/start.s.bak"
empty:    .asciz ""

.text
.globl _start
_start:
    .irp path, assembly, header
        leaq  \path(%rip), %rdi
        call  std_is_asm_file
        cmpq  $1, %rax
        jne   .Lfail
    .endr
    .irp path, backup, empty
        leaq  \path(%rip), %rdi
        call  std_is_asm_file
        testq %rax, %rax
        jne   .Lfail
    .endr
    std_exit $0
.Lfail:
    std_exit $1
