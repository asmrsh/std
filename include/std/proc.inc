# std/proc.inc — Process spawning (fork/execve/wait4 & stdout capture) via raw syscalls
# Namespace prefix: std_

.ifndef STD_PROC_INC
.equ STD_PROC_INC, 1
.include "gas-macros/stack.inc"

.include "gas-macros/elf.inc"

.include "std/syscall.inc"

# Blocking wait with a pointer to a 32-bit status slot.
# asmr-api: in: child PID, status pointer | clobber: rax, rcx, rdx, rsi, rdi, r10, r11, flags | ret: raw kernel result in rax
.macro std_wait_pid pid, status
    movq  \pid, %rdi
    movq  \status, %rsi
    xorq  %rdx, %rdx
    xorq  %r10, %r10
    movq  $STD_SYS_WAIT4, %rax
    syscall
.endm

.macro std_close_pipe_end address
    movq  $STD_SYS_CLOSE, %rax
    movslq \address, %rdi
    syscall
.endm

.macro std_fork_branch failed, parent
    linux_syscall0 $STD_SYS_FORK
    cmpq  $0, %rax
    jl    \failed
    jnz   \parent
.endm

# rdi = exe_path, rsi = argv, rdx = envp -> rax = child exit code (or <0 on fork error)
.gas_comdat std_spawn_wait
.globl std_spawn_wait
std_spawn_wait: # asmr-api: in: rdi, rsi, rdx | clobber: rax, rcx, rdx, rsi, rdi, r10, r11 | ret: rax
    gas_push r12, r13, r14
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rdx, %r14
    std_fork_branch 3f, 1f
    # child
    linux_syscall3 $STD_SYS_EXECVE, %r12, %r13, %r14
    std_exit $127
1:
    # parent: wait4(pid, &status, 0, NULL)
    subq  $16, %rsp
    movl  $0, (%rsp)
    std_wait_pid %rax, %rsp
    movl  (%rsp), %eax
    shrl  $8, %eax
    andl  $0xff, %eax
    addq  $16, %rsp
3:
    gas_pop r14, r13, r12
    ret

# rdi = exe_path, rsi = argv, rdx = envp, rcx = out_buf, r8 = out_cap -> rax = bytes read (NUL-terminated) or -1
.gas_comdat std_spawn_capture
.globl std_spawn_capture
std_spawn_capture: # asmr-api: in: rdi, rsi, rdx, rcx, r8 | clobber: rax, rcx, rdx, rsi, rdi, r10, r11 | ret: rax
    gas_push rbx, r12, r13, r14, r15
    subq  $32, %rsp
    # save args: [rsp+0..8]=pipefd, [rsp+8]=exe, [rsp+16]=argv, [rsp+24]=envp
    movq  %rdi, 8(%rsp)
    movq  %rsi, 16(%rsp)
    movq  %rdx, 24(%rsp)
    movq  %rcx, %r12      # out_buf
    movq  %r8,  %r13      # out_cap
    decq  %r13            # reserve NUL

    linux_syscall1 $STD_SYS_PIPE, %rsp
    cmpq  $0, %rax
    jl    9f

    std_fork_branch 9f, 1f

    # child: close read end, dup2 write end -> stdout, close write end, execve
    std_close_pipe_end (%rsp)
    movq  $STD_SYS_DUP2, %rax
    movslq 4(%rsp), %rdi
    movq  $STD_STDOUT, %rsi
    syscall
    std_close_pipe_end 4(%rsp)
    linux_syscall3 $STD_SYS_EXECVE, 8(%rsp), 16(%rsp), 24(%rsp)
    std_exit $127

1:
    movq  %rax, %rbx      # child pid
    std_close_pipe_end 4(%rsp)
    movslq (%rsp), %r14   # read fd
    xorq  %r15, %r15      # total read
    std_transfer_loop $STD_SYS_READ, %r14, %r12, %r15, %r13, 3f, 3f
3:
    movb  $0, (%r12,%r15,1)
    linux_syscall1 $STD_SYS_CLOSE, %r14
    # wait4
    movl  $0, (%rsp)
    std_wait_pid %rbx, %rsp
    movq  %r15, %rax
    jmp   10f
9:
    movq  $-1, %rax
10:
    addq  $32, %rsp
    gas_pop r15, r14, r13, r12, rbx
    ret

.purgem std_close_pipe_end
.purgem std_fork_branch
.text
.endif
