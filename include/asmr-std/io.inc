# asmr-std/io.inc — File, directory, hardlink, and mmap I/O via raw Linux syscalls
# Namespace prefix: asmr_std_

.ifndef ASMR_STD_IO_INC
.equ ASMR_STD_IO_INC, 1

.include "asmr-std/syscall.inc"
.include "asmr-std/mem.inc"

# rdi = fd, rsi = buf, rdx = len -> rax = bytes written or <0
.section .text.asmr_std_write_all,"axG",@progbits,asmr_std_write_all,comdat
.globl asmr_std_write_all
asmr_std_write_all:
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rdx, %r14
    xorq  %r15, %r15
1:
    cmpq  %r14, %r15
    jge   3f
    movq  $ASMR_STD_SYS_WRITE, %rax
    movq  %r12, %rdi
    leaq  (%r13,%r15,1), %rsi
    movq  %r14, %rdx
    subq  %r15, %rdx
    syscall
    cmpq  $0, %rax
    jle   2f
    addq  %rax, %r15
    jmp   1b
2:
    movq  %rax, %r15
3:
    movq  %r15, %rax
    popq  %r15
    popq  %r14
    popq  %r13
    popq  %r12
    ret

# rdi = NUL-terminated string -> stdout
.section .text.asmr_std_print,"axG",@progbits,asmr_std_print,comdat
.globl asmr_std_print
asmr_std_print:
    pushq %rdi
    call  asmr_std_strlen
    movq  %rax, %rdx
    popq  %rsi
    movq  $ASMR_STD_STDOUT, %rdi
    jmp   asmr_std_write_all

# rdi = NUL-terminated string -> stderr
.section .text.asmr_std_eprint,"axG",@progbits,asmr_std_eprint,comdat
.globl asmr_std_eprint
asmr_std_eprint:
    pushq %rdi
    call  asmr_std_strlen
    movq  %rax, %rdx
    popq  %rsi
    movq  $ASMR_STD_STDERR, %rdi
    jmp   asmr_std_write_all

# rdi = path, rsi = buf, rdx = cap (reserves 1 byte for NUL) -> rax = bytes read or <0
.section .text.asmr_std_read_file,"axG",@progbits,asmr_std_read_file,comdat
.globl asmr_std_read_file
asmr_std_read_file:
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq  %rsi, %r13
    movq  %rdx, %r14
    decq  %r14
    movq  $ASMR_STD_SYS_OPEN, %rax
    movq  $ASMR_STD_O_RDONLY, %rsi
    xorq  %rdx, %rdx
    syscall
    cmpq  $0, %rax
    jl    3f
    movq  %rax, %r12
    xorq  %r15, %r15
1:
    cmpq  %r14, %r15
    jge   2f
    movq  $ASMR_STD_SYS_READ, %rax
    movq  %r12, %rdi
    leaq  (%r13,%r15,1), %rsi
    movq  %r14, %rdx
    subq  %r15, %rdx
    syscall
    cmpq  $0, %rax
    jle   2f
    addq  %rax, %r15
    jmp   1b
2:
    movb  $0, (%r13,%r15,1)
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movq  %r12, %rdi
    syscall
    movq  %r15, %rax
3:
    popq  %r15
    popq  %r14
    popq  %r13
    popq  %r12
    ret

# rdi = path, rsi = buf, rdx = len, rcx = open flags -> rax = 0 on success or <0
.section .text.asmr_std_write_file_flags,"axG",@progbits,asmr_std_write_file_flags,comdat
.globl asmr_std_write_file_flags
asmr_std_write_file_flags:
    pushq %r12
    pushq %r13
    pushq %r14
    movq  %rsi, %r13
    movq  %rdx, %r14
    movq  $ASMR_STD_SYS_OPEN, %rax
    movq  %rcx, %rsi
    movq  $0644, %rdx
    syscall
    cmpq  $0, %rax
    jl    2f
    movq  %rax, %r12
    movq  %r12, %rdi
    movq  %r13, %rsi
    movq  %r14, %rdx
    call  asmr_std_write_all
    pushq %rax
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movq  %r12, %rdi
    syscall
    popq  %rax
    cmpq  $0, %rax
    jl    2f
    xorq  %rax, %rax
2:
    popq  %r14
    popq  %r13
    popq  %r12
    ret

# rdi = path, rsi = buf, rdx = len -> rax = 0 on success or <0
.section .text.asmr_std_write_file,"axG",@progbits,asmr_std_write_file,comdat
.globl asmr_std_write_file
asmr_std_write_file:
    movq  $(ASMR_STD_O_WRONLY | ASMR_STD_O_CREAT | ASMR_STD_O_TRUNC), %rcx
    jmp   asmr_std_write_file_flags

# rdi = path, rsi = buf, rdx = len -> rax = 0 on success or <0
.section .text.asmr_std_append_file,"axG",@progbits,asmr_std_append_file,comdat
.globl asmr_std_append_file
asmr_std_append_file:
    movq  $(ASMR_STD_O_WRONLY | ASMR_STD_O_CREAT | ASMR_STD_O_APPEND), %rcx
    jmp   asmr_std_write_file_flags

# rdi = path -> rax = 1 if exists else 0
.section .text.asmr_std_file_exists,"axG",@progbits,asmr_std_file_exists,comdat
.globl asmr_std_file_exists
asmr_std_file_exists:
    subq  $152, %rsp
    movq  $ASMR_STD_SYS_STAT, %rax
    movq  %rsp, %rsi
    syscall
    addq  $152, %rsp
    testq %rax, %rax
    sete  %al
    movzbl %al, %eax
    ret

# rdi = path -> creates directory and all missing parents (mkdir -p)
.section .text.asmr_std_mkdir_p,"axG",@progbits,asmr_std_mkdir_p,comdat
.globl asmr_std_mkdir_p
asmr_std_mkdir_p:
    pushq %r12
    pushq %r13
    subq  $1024, %rsp
    movq  %rdi, %rsi
    movq  %rsp, %rdi
    call  asmr_std_strcpy
    movq  %rsp, %r12
    movq  %r12, %r13
    cmpb  $'/', (%r13)
    jne   1f
    incq  %r13
1:
    movzbl (%r13), %eax
    testl  %eax, %eax
    jz     2f
    cmpl   $'/', %eax
    jne    11f
    movb   $0, (%r13)
    movq   $ASMR_STD_SYS_MKDIR, %rax
    movq   %r12, %rdi
    movq   $0755, %rsi
    syscall
    movb   $'/', (%r13)
11:
    incq   %r13
    jmp    1b
2:
    movq   $ASMR_STD_SYS_MKDIR, %rax
    movq   %r12, %rdi
    movq   $0755, %rsi
    syscall
    xorq   %rax, %rax
    addq   $1024, %rsp
    popq   %r13
    popq   %r12
    ret

# rdi = src_path, rsi = dst_path -> hardlink (unlink+link), fallback to copy on EXDEV
.section .text.asmr_std_hardlink_or_copy,"axG",@progbits,asmr_std_hardlink_or_copy,comdat
.globl asmr_std_hardlink_or_copy
asmr_std_hardlink_or_copy:
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq  %rdi, %r12
    movq  %rsi, %r13
    # remove existing dst
    movq  $ASMR_STD_SYS_UNLINK, %rax
    movq  %r13, %rdi
    syscall
    # try hardlink
    movq  $ASMR_STD_SYS_LINK, %rax
    movq  %r12, %rdi
    movq  %r13, %rsi
    syscall
    testq %rax, %rax
    jz    3f
    # fallback: copy via 8KB stack buffer
    movq  $ASMR_STD_SYS_OPEN, %rax
    movq  %r12, %rdi
    movq  $ASMR_STD_O_RDONLY, %rsi
    xorq  %rdx, %rdx
    syscall
    cmpq  $0, %rax
    jl    3f
    movq  %rax, %r14
    movq  $ASMR_STD_SYS_OPEN, %rax
    movq  %r13, %rdi
    movq  $(ASMR_STD_O_WRONLY | ASMR_STD_O_CREAT | ASMR_STD_O_TRUNC), %rsi
    movq  $0644, %rdx
    syscall
    cmpq  $0, %rax
    jl    2f
    movq  %rax, %r15
    subq  $4096, %rsp
1:
    movq  $ASMR_STD_SYS_READ, %rax
    movq  %r14, %rdi
    movq  %rsp, %rsi
    movq  $4096, %rdx
    syscall
    cmpq  $0, %rax
    jle   11f
    movq  %r15, %rdi
    movq  %rsp, %rsi
    movq  %rax, %rdx
    call  asmr_std_write_all
    jmp   1b
11:
    addq  $4096, %rsp
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movq  %r15, %rdi
    syscall
2:
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movq  %r14, %rdi
    syscall
    xorq  %rax, %rax
3:
    popq  %r15
    popq  %r14
    popq  %r13
    popq  %r12
    ret

# rdi = size -> rax = anonymous mmap pointer (or 0 on failure)
.section .text.asmr_std_alloc,"axG",@progbits,asmr_std_alloc,comdat
.globl asmr_std_alloc
asmr_std_alloc:
    movq  %rdi, %rsi
    xorq  %rdi, %rdi
    movq  $(ASMR_STD_PROT_READ | ASMR_STD_PROT_WRITE), %rdx
    movq  $(ASMR_STD_MAP_PRIVATE | ASMR_STD_MAP_ANONYMOUS), %r10
    movq  $-1, %r8
    xorq  %r9, %r9
    movq  $ASMR_STD_SYS_MMAP, %rax
    syscall
    cmpq  $-4095, %rax
    jb    1f
    xorq  %rax, %rax
1:
    ret

# Shared strings for asmr_std_is_asm_file and asmr_std_walk_asm (COMDAT rodata)
.section .rodata.asmr_std_walk_asm,"aG",@progbits,asmr_std_walk_asm,comdat
.Lasmr_std_ext_s:      .asciz ".s"
.Lasmr_std_ext_inc:    .asciz ".inc"
.Lasmr_std_skip_git:   .asciz ".git"
.Lasmr_std_skip_asmr:  .asciz ".asmr"
.Lasmr_std_skip_tgt:   .asciz "target"
.Lasmr_std_skip_ag:    .asciz ".agents"
.Lasmr_std_slash:      .asciz "/"

# rdi = path -> rax = 1 if ends with ".s" or ".inc" else 0
.section .text.asmr_std_is_asm_file,"axG",@progbits,asmr_std_is_asm_file,comdat
.globl asmr_std_is_asm_file
asmr_std_is_asm_file:
    pushq %rbx
    movq  %rdi, %rbx
    leaq  .Lasmr_std_ext_s(%rip), %rsi
    call  asm_mem_ends_with
    testl %eax, %eax
    jnz   1f
    movq  %rbx, %rdi
    leaq  .Lasmr_std_ext_inc(%rip), %rsi
    call  asm_mem_ends_with
1:
    popq  %rbx
    ret

# rdi = path (file or dir), rsi = callback fn(const char *path)
# Recursively walks directories skipping . / .. / .git / .asmr / target / .agents,
# invoking callback for every .s / .inc file.
.section .text.asmr_std_walk_asm,"axG",@progbits,asmr_std_walk_asm,comdat
.globl asmr_std_walk_asm
asmr_std_walk_asm:
    pushq %rbp
    movq  %rsp, %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    subq  $4616, %rsp              # [0..4095]=dirent buf, [4096..4607]=child path
    movq  %rdi, %r12               # dir/file path
    movq  %rsi, %r13               # callback

    movq  $ASMR_STD_SYS_OPENAT, %rax
    movq  $-100, %rdi
    movq  %r12, %rsi
    movq  $(ASMR_STD_O_RDONLY | ASMR_STD_O_DIRECTORY), %rdx
    xorq  %r10, %r10
    syscall
    cmpq  $0, %rax
    jge   1f
    # Not a directory -> if regular .s/.inc file, invoke callback directly
    movq  %r12, %rdi
    call  asmr_std_is_asm_file
    testl %eax, %eax
    jz    9f
    movq  %r12, %rdi
    call  *%r13
    jmp   9f
1:
    movq  %rax, %r14               # dir fd
2:
    movq  $ASMR_STD_SYS_GETDENTS64, %rax
    movq  %r14, %rdi
    movq  %rsp, %rsi
    movq  $4096, %rdx
    syscall
    cmpq  $0, %rax
    jle   8f
    movq  %rax, %r15               # bytes read
    xorq  %rbx, %rbx               # offset
3:
    cmpq  %r15, %rbx
    jge   2b
    leaq  (%rsp,%rbx,1), %rcx
    movzwl 16(%rcx), %eax          # d_reclen
    movzbl 18(%rcx), %edx          # d_type
    leaq  19(%rcx), %rdi           # d_name
    pushq %rax                     # save d_reclen
    pushq %rdx                     # save d_type
    pushq %rdi                     # save d_name

    # Skip "." and ".."
    cmpb  $'.', (%rdi)
    jne   4f
    cmpb  $0, 1(%rdi)
    je    7f
    cmpb  $'.', 1(%rdi)
    jne   4f
    cmpb  $0, 2(%rdi)
    je    7f
4:
    # Skip .git, .asmr, target, .agents
    movq  (%rsp), %rdi
    leaq  .Lasmr_std_skip_git(%rip), %rsi
    call  asm_mem_streq
    testl %eax, %eax
    jnz   7f
    movq  (%rsp), %rdi
    leaq  .Lasmr_std_skip_asmr(%rip), %rsi
    call  asm_mem_streq
    testl %eax, %eax
    jnz   7f
    movq  (%rsp), %rdi
    leaq  .Lasmr_std_skip_tgt(%rip), %rsi
    call  asm_mem_streq
    testl %eax, %eax
    jnz   7f
    movq  (%rsp), %rdi
    leaq  .Lasmr_std_skip_ag(%rip), %rsi
    call  asm_mem_streq
    testl %eax, %eax
    jnz   7f

    # Build child path at 4096+24(%rsp) (3 pushes = 24 bytes)
    leaq  4120(%rsp), %rdi
    movq  %r12, %rsi
    call  asm_mem_strcpy
    leaq  4120(%rsp), %rdi
    leaq  .Lasmr_std_slash(%rip), %rsi
    call  asm_mem_strcat
    leaq  4120(%rsp), %rdi
    movq  (%rsp), %rsi
    call  asm_mem_strcat

    movq  8(%rsp), %rdx            # d_type
    cmpq  $4, %rdx                 # DT_DIR
    je    5f
    cmpq  $8, %rdx                 # DT_REG
    je    6f
    cmpq  $0, %rdx                 # DT_UNKNOWN
    jne   7f
6:
    movq  (%rsp), %rdi
    call  asmr_std_is_asm_file
    testl %eax, %eax
    jz    7f
    leaq  4120(%rsp), %rdi
    call  *%r13
    jmp   7f
5:
    leaq  4120(%rsp), %rdi
    movq  %r13, %rsi
    call  asmr_std_walk_asm
7:
    popq  %rdi
    popq  %rdx
    popq  %rax
    addq  %rax, %rbx
    jmp   3b
8:
    movq  $ASMR_STD_SYS_CLOSE, %rax
    movq  %r14, %rdi
    syscall
9:
    addq  $4616, %rsp
    popq  %r15
    popq  %r14
    popq  %r13
    popq  %r12
    popq  %rbx
    popq  %rbp
    ret

.text
.endif
