# std/syscall.inc — Linux x86_64 syscall facade over linux (GNU Assembler)
# Namespace prefix: std_ / STD_

.ifndef STD_SYSCALL_INC
.equ STD_SYSCALL_INC, 1

.include "linux/syscall.inc"
.include "linux/fcntl.inc"
.include "linux/errno.inc"

.equ STD_SYS_READ,       LINUX_READ
.equ STD_SYS_WRITE,      LINUX_WRITE
.equ STD_SYS_OPEN,       LINUX_OPEN
.equ STD_SYS_CLOSE,      LINUX_CLOSE
.equ STD_SYS_STAT,       LINUX_STAT
.equ STD_SYS_FSTAT,      LINUX_FSTAT
.equ STD_SYS_MMAP,       LINUX_MMAP
.equ STD_SYS_MUNMAP,     LINUX_MUNMAP
.equ STD_SYS_PIPE,       LINUX_PIPE
.equ STD_SYS_DUP2,       LINUX_DUP2
.equ STD_SYS_FORK,       LINUX_FORK
.equ STD_SYS_EXECVE,     LINUX_EXECVE
.equ STD_SYS_EXIT,       LINUX_EXIT
.equ STD_SYS_WAIT4,      LINUX_WAIT4
.equ STD_SYS_GETCWD,     LINUX_GETCWD
.equ STD_SYS_CHDIR,      LINUX_CHDIR
.equ STD_SYS_RENAME,     LINUX_RENAME
.equ STD_SYS_MKDIR,      LINUX_MKDIR
.equ STD_SYS_LINK,       LINUX_LINK
.equ STD_SYS_UNLINK,     LINUX_UNLINK
.equ STD_SYS_READLINK,   LINUX_READLINK
.equ STD_SYS_CHMOD,      LINUX_CHMOD
.equ STD_SYS_GETDENTS64, LINUX_GETDENTS64
.equ STD_SYS_OPENAT,     LINUX_OPENAT

.equ STD_STDIN,          LINUX_STDIN
.equ STD_STDOUT,         LINUX_STDOUT
.equ STD_STDERR,         LINUX_STDERR

.equ STD_O_RDONLY,       LINUX_O_RDONLY
.equ STD_O_WRONLY,       LINUX_O_WRONLY
.equ STD_O_RDWR,         LINUX_O_RDWR
.equ STD_O_CREAT,        LINUX_O_CREAT
.equ STD_O_TRUNC,        LINUX_O_TRUNC
.equ STD_O_APPEND,       LINUX_O_APPEND
.equ STD_O_DIRECTORY,    LINUX_O_DIRECTORY

.equ STD_PROT_READ,      LINUX_PROT_READ
.equ STD_PROT_WRITE,     LINUX_PROT_WRITE
.equ STD_MAP_PRIVATE,    LINUX_MAP_PRIVATE
.equ STD_MAP_ANONYMOUS,  LINUX_MAP_ANONYMOUS

.macro std_write fd, buf, len
    movq $LINUX_WRITE, %rax
    movq \fd, %rdi
    leaq \buf(%rip), %rsi
    movq \len, %rdx
    syscall
.endm

.macro std_exit code
    movq $LINUX_EXIT, %rax
    movq \code, %rdi
    syscall
.endm

.endif
