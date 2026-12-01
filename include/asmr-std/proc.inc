# asmr-std/proc.inc — Process spawning (fork/execve/wait4 & stdout capture) via raw syscalls
# Namespace prefix: asmr_std_

.ifndef ASMR_STD_PROC_INC
.equ ASMR_STD_PROC_INC, 1

.include "asmr-std/syscall.inc"

# rdi = exe_path, rsi = argv, rdx = envp -> rax = child exit code (or <0 on fork error)
.section .text.asmr_std_spawn_wait,"axG",@progbits,asmr_std_spawn_wait,comdat
.globl asmr_std_spawn_wait
asmr_std_spawn_wait:
    pushq %r12
    pushq %r13
    pushq %r14
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rdx, %r14
    movq  $ASMR_STD_SYS_FORK, %rax
    syscall
    cmpq  $0, %rax
    jl    3f
    jnz   1f
    # child
    movq  $ASMR_STD_SYS_EXECVE, %rax
    movq  %r12, %rdi
    movq  %r13, %rsi
    movq  %r14, %rdx
    syscall
    movq  $ASMR_STD_SYS_EXIT, %rax
    movq  $127, %rdi
    syscall
1:
    # parent: wait4(pid, &status, 0, NULL)
    subq  $16, %rsp
    movl  $0, (%rsp)
    movq  %rax, %rdi
    movq  %rsp, %rsi
    xorq  %rdx, %rdx
    xorq  %r10, %r10
    movq  $ASMR_STD_SYS_WAIT4, %rax
    syscall
    movl  (%rsp), %eax
    shrl  $8, %eax
    andl  $0xff, %eax
    addq  $16, %rsp
3:
    popq  %r14
    popq  %r13
    popq  %r12
    ret

# rdi = exe_path, rsi = argv, rdx = envp, rcx = out_buf, r8 = out_cap -> rax = bytes read (NUL-terminated) or -1
.section .text.asmr_std_spawn_capture,"axG",@progbits,asmr_std_spawn_capture,comdat
.globl asmr_std_spawn_capture
asmr_std_spawn_capture:
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    subq  $32, %rsp
    # save args: [rsp+0..8]=pipefd, [rsp+8]=exe, [rsp+16]=argv, [rsp+24]=envp
    movq  %rdi, 8(%rsp)
    movq  %rsi, 16(%rsp)
    movq  %rdx, 24(%rsp)
    movq  %rcx, %r12      # out_buf
    movq  %r8,  %r13      # out_cap
    decq  %r13            # reserve NUL

    movq  $ASMR_STD_SYS_PIPE, %rax
    movq  %rsp, %rdi
    syscall
    cmpq  $0, %rax
    jl    9f

    movq  $ASMR_STD_SYS_FORK, %rax
    syscall
    cmpq  $0, %rax
    jl    9f
    jnz   1f

    # child: close read end, dup2 write end -> stdout, close write end, execve
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movslq (%rsp), %rdi
    syscall
    movq  $ASMR_STD_SYS_DUP2, %rax
    movslq 4(%rsp), %rdi
    movq  $ASMR_STD_STDOUT, %rsi
    syscall
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movslq 4(%rsp), %rdi
    syscall
    movq  $ASMR_STD_SYS_EXECVE, %rax
    movq  8(%rsp), %rdi
    movq  16(%rsp), %rsi
    movq  24(%rsp), %rdx
    syscall
    movq  $ASMR_STD_SYS_EXIT, %rax
    movq  $127, %rdi
    syscall

1:
    movq  %rax, %rbx      # child pid
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movslq 4(%rsp), %rdi
    syscall
    movslq (%rsp), %r14   # read fd
    xorq  %r15, %r15      # total read
2:
    cmpq  %r13, %r15
    jge   3f
    movq  $ASMR_STD_SYS_READ, %rax
    movq  %r14, %rdi
    leaq  (%r12,%r15,1), %rsi
    movq  %r13, %rdx
    subq  %r15, %rdx
    syscall
    cmpq  $0, %rax
    jle   3f
    addq  %rax, %r15
    jmp   2b
3:
    movb  $0, (%r12,%r15,1)
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movq  %r14, %rdi
    syscall
    # wait4
    movl  $0, (%rsp)
    movq  %rbx, %rdi
    movq  %rsp, %rsi
    xorq  %rdx, %rdx
    xorq  %r10, %r10
    movq  $ASMR_STD_SYS_WAIT4, %rax
    syscall
    movq  %r15, %rax
    jmp   10f
9:
    movq  $-1, %rax
10:
    addq  $32, %rsp
    popq  %r15
    popq  %r14
    popq  %r13
    popq  %r12
    popq  %rbx
    ret

.text
.endif
