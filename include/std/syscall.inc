# std/syscall.inc — Linux x86_64 syscall facade over linux (GNU Assembler)
# Namespace prefix: std_ / STD_

.ifndef STD_SYSCALL_INC
.equ STD_SYSCALL_INC, 1

.include "gas-macros/equ.inc"

.include "linux/syscall.inc"
.include "linux/fcntl.inc"
.include "linux/errno.inc"

# Keep the existing STD names as aliases of the matching Linux constants.
.macro std_linux_aliases dest, source, names:vararg
    .irp name, \names
        .equ \dest\()\name, \source\()\name
    .endr
.endm

std_linux_aliases STD_SYS_, LINUX_, READ, WRITE, OPEN, CLOSE, STAT, FSTAT, MMAP
std_linux_aliases STD_SYS_, LINUX_, MUNMAP, PIPE, DUP2, FORK, EXECVE, EXIT, WAIT4
std_linux_aliases STD_SYS_, LINUX_, GETCWD, CHDIR, RENAME, MKDIR, LINK, UNLINK
std_linux_aliases STD_SYS_, LINUX_, READLINK, CHMOD, GETDENTS64, OPENAT
std_linux_aliases STD_, LINUX_, STDIN, STDOUT, STDERR, O_RDONLY, O_WRONLY, O_RDWR
std_linux_aliases STD_, LINUX_, O_CREAT, O_TRUNC, O_APPEND, O_DIRECTORY
std_linux_aliases STD_, LINUX_, PROT_READ, PROT_WRITE, MAP_PRIVATE, MAP_ANONYMOUS
.purgem std_linux_aliases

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
# asmr-api: in: syscall number operand, distinct callee-saved fd, buffer, offset and limit registers, done and stopped labels | clobber: offset, rax, rcx, rdx, rsi, rdi, r11, flags | ret: advances offset by bytes transferred then jumps to done at limit or stopped on EOF or error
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
