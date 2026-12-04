# std/syscall.inc — Linux x86_64 syscall facade over linux (GNU Assembler)
# Namespace prefix: std_ / STD_

.ifndef STD_SYSCALL_INC
.equ STD_SYSCALL_INC, 1

.include "gas-macros/equ.inc"

.include "linux/syscall.inc"
.include "linux/fcntl.inc"
.include "linux/errno.inc"

gas_equ STD_SYS_, "READ, LINUX_READ", "WRITE, LINUX_WRITE", "OPEN, LINUX_OPEN", "CLOSE, LINUX_CLOSE"
gas_equ STD_SYS_, "STAT, LINUX_STAT", "FSTAT, LINUX_FSTAT", "MMAP, LINUX_MMAP"
gas_equ STD_SYS_, "MUNMAP, LINUX_MUNMAP", "PIPE, LINUX_PIPE", "DUP2, LINUX_DUP2", "FORK, LINUX_FORK"
gas_equ STD_SYS_, "EXECVE, LINUX_EXECVE", "EXIT, LINUX_EXIT", "WAIT4, LINUX_WAIT4"
gas_equ STD_SYS_, "GETCWD, LINUX_GETCWD", "CHDIR, LINUX_CHDIR", "RENAME, LINUX_RENAME"
gas_equ STD_SYS_, "MKDIR, LINUX_MKDIR", "LINK, LINUX_LINK", "UNLINK, LINUX_UNLINK"
gas_equ STD_SYS_, "READLINK, LINUX_READLINK", "CHMOD, LINUX_CHMOD", "GETDENTS64, LINUX_GETDENTS64"
.equ STD_SYS_OPENAT,     LINUX_OPENAT

gas_equ STD_, "STDIN, LINUX_STDIN", "STDOUT, LINUX_STDOUT", "STDERR, LINUX_STDERR"

gas_equ STD_O_, "RDONLY, LINUX_O_RDONLY", "WRONLY, LINUX_O_WRONLY", "RDWR, LINUX_O_RDWR"
gas_equ STD_O_, "CREAT, LINUX_O_CREAT", "TRUNC, LINUX_O_TRUNC", "APPEND, LINUX_O_APPEND"
.equ STD_O_DIRECTORY,    LINUX_O_DIRECTORY

gas_equ STD_PROT_, "READ, LINUX_PROT_READ", "WRITE, LINUX_PROT_WRITE"
gas_equ STD_MAP_, "PRIVATE, LINUX_MAP_PRIVATE", "ANONYMOUS, LINUX_MAP_ANONYMOUS"

.macro std_write fd, buf, len
    movq $LINUX_WRITE, %rax
    movq \fd, %rdi
    leaq \buf(%rip), %rsi
    movq \len, %rdx
    syscall
.endm

.macro std_exit code
    linux_syscall1 $LINUX_EXIT, \code
.endm

# Read/write buf[offset:limit] until full (done) or %rax <= 0 (stopped).
# Pass fd, buf, offset and limit in distinct callee-saved registers.
# Updates offset and clobbers %rax, %rdi, %rsi, %rdx, %rcx, %r11 and flags.
.macro std_transfer_loop nr, fd, buf, offset, limit, done, stopped
.Lstd_transfer_\@:
    cmpq  \limit, \offset
    jge   \done
    movq  \nr, %rax
    movq  \fd, %rdi
    leaq  (\buf,\offset,1), %rsi
    movq  \limit, %rdx
    subq  \offset, %rdx
    syscall
    testq %rax, %rax
    jle   \stopped
    addq  %rax, \offset
    jmp   .Lstd_transfer_\@
.endm

.endif
