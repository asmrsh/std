# asmr-std/syscall.inc — Linux x86_64 syscall constants & macros (GNU Assembler)
# Namespace prefix: asmr_std_ / ASMR_STD_

.equ ASMR_STD_SYS_READ,  0
.equ ASMR_STD_SYS_WRITE, 1
.equ ASMR_STD_SYS_EXIT,  60

.equ ASMR_STD_STDIN,     0
.equ ASMR_STD_STDOUT,    1
.equ ASMR_STD_STDERR,    2

.macro asmr_std_write fd, buf, len
    movq $ASMR_STD_SYS_WRITE, %rax
    movq \fd, %rdi
    leaq \buf(%rip), %rsi
    movq \len, %rdx
    syscall
.endm

.macro asmr_std_exit code
    movq $ASMR_STD_SYS_EXIT, %rax
    movq \code, %rdi
    syscall
.endm
