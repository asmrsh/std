# asmr-std/syscall.inc — Linux x86_64 syscall constants & macros (GNU Assembler)
# Namespace prefix: asmr_std_ / ASMR_STD_

.ifndef ASMR_STD_SYSCALL_INC
.equ ASMR_STD_SYSCALL_INC, 1

.equ ASMR_STD_SYS_READ,       0
.equ ASMR_STD_SYS_WRITE,      1
.equ ASMR_STD_SYS_OPEN,       2
.equ ASMR_STD_SYS_CLOSE,      3
.equ ASMR_STD_SYS_STAT,       4
.equ ASMR_STD_SYS_FSTAT,      5
.equ ASMR_STD_SYS_MMAP,       9
.equ ASMR_STD_SYS_MUNMAP,     11
.equ ASMR_STD_SYS_PIPE,       22
.equ ASMR_STD_SYS_DUP2,       33
.equ ASMR_STD_SYS_FORK,       57
.equ ASMR_STD_SYS_EXECVE,     59
.equ ASMR_STD_SYS_EXIT,       60
.equ ASMR_STD_SYS_WAIT4,      61
.equ ASMR_STD_SYS_GETCWD,     79
.equ ASMR_STD_SYS_CHDIR,      80
.equ ASMR_STD_SYS_RENAME,     82
.equ ASMR_STD_SYS_MKDIR,      83
.equ ASMR_STD_SYS_LINK,       86
.equ ASMR_STD_SYS_UNLINK,     87
.equ ASMR_STD_SYS_READLINK,   89
.equ ASMR_STD_SYS_CHMOD,      90
.equ ASMR_STD_SYS_GETDENTS64, 217
.equ ASMR_STD_SYS_OPENAT,     257

.equ ASMR_STD_STDIN,          0
.equ ASMR_STD_STDOUT,         1
.equ ASMR_STD_STDERR,         2

.equ ASMR_STD_O_RDONLY,       0
.equ ASMR_STD_O_WRONLY,       1
.equ ASMR_STD_O_RDWR,         2
.equ ASMR_STD_O_CREAT,        64
.equ ASMR_STD_O_TRUNC,        512
.equ ASMR_STD_O_APPEND,       1024
.equ ASMR_STD_O_DIRECTORY,    65536

.equ ASMR_STD_PROT_READ,      1
.equ ASMR_STD_PROT_WRITE,     2
.equ ASMR_STD_MAP_PRIVATE,    2
.equ ASMR_STD_MAP_ANONYMOUS,  32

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

.endif
