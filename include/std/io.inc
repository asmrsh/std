# std/io.inc — File, directory, hardlink, and mmap I/O via raw Linux syscalls
# Namespace prefix: std_

.ifndef STD_IO_INC
.equ STD_IO_INC, 1
.include "gas-macros/stack.inc"

.include "gas-macros/elf.inc"
.include "gas-macros/mmap.inc"

.include "std/syscall.inc"
.include "std/mem.inc"

# rdi = fd, rsi = buf, rdx = len -> rax = bytes written or <0
.gas_comdat std_write_all
.globl std_write_all
std_write_all: # asmr-api: in: rdi, rsi, rdx | clobber: rax, rcx, rdx, rsi, rdi, r11 | ret: rax
    gas_push r12, r13, r14, r15
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rdx, %r14
    xorq  %r15, %r15
    std_transfer_loop $STD_SYS_WRITE, %r12, %r13, %r15, %r14, 3f, 2f
2:
    movq  %rax, %r15
3:
    movq  %r15, %rax
    gas_pop r15, r14, r13, r12
    ret

# Write the NUL-terminated string in %rdi to a fixed descriptor.
.macro std_print_fd fd
    pushq %rdi
    call  mem_strlen
    movq  %rax, %rdx
    popq  %rsi
    movq  $\fd, %rdi
    jmp   std_write_all
.endm

.gas_comdat std_print
.globl std_print
std_print: # asmr-api: in: rdi | clobber: rax, rcx, rdx, rsi, rdi, r8, r9, r10, r11 | ret: rax
    std_print_fd STD_STDOUT

.gas_comdat std_eprint
.globl std_eprint
std_eprint: # asmr-api: in: rdi | clobber: rax, rcx, rdx, rsi, rdi, r8, r9, r10, r11 | ret: rax
    std_print_fd STD_STDERR
.purgem std_print_fd

# rdi = path, rsi = buf, rdx = cap (reserves 1 byte for NUL) -> rax = bytes read or <0
.gas_comdat std_read_file
.globl std_read_file
std_read_file: # asmr-api: in: rdi, rsi, rdx | clobber: rax, rcx, rdx, rsi, rdi, r11 | ret: rax
    gas_push r12, r13, r14, r15
    movq  %rsi, %r13
    movq  %rdx, %r14
    decq  %r14
    movq  $STD_SYS_OPEN, %rax
    movq  $STD_O_RDONLY, %rsi
    xorq  %rdx, %rdx
    syscall
    testq %rax, %rax
    jl    3f
    movq  %rax, %r12
    xorq  %r15, %r15
    std_transfer_loop $STD_SYS_READ, %r12, %r13, %r15, %r14, 2f, 2f
2:
    movb  $0, (%r13,%r15,1)
    linux_syscall1 $STD_SYS_CLOSE, %r12
    movq  %r15, %rax
3:
    gas_pop r15, r14, r13, r12
    ret

# rdi = path, rsi = buf, rdx = len, rcx = open flags -> rax = 0 on success or <0
.gas_comdat std_write_file_flags
.globl std_write_file_flags
std_write_file_flags: # asmr-api: in: rdi, rsi, rdx, rcx | clobber: rax, rcx, rdx, rsi, rdi, r11 | ret: rax
    gas_push r12, r13, r14
    movq  %rsi, %r13
    movq  %rdx, %r14
    movq  %rcx, %rsi
    movq  $0644, %rdx
    linux_syscall0 $STD_SYS_OPEN
    testq %rax, %rax
    jl    2f
    movq  %rax, %r12
    movq  %r12, %rdi
    movq  %r13, %rsi
    movq  %r14, %rdx
    call  std_write_all
    pushq %rax
    linux_syscall1 $STD_SYS_CLOSE, %r12
    gas_pop rax
    testq %rax, %rax
    jl    2f
    xorq  %rax, %rax
2:
    gas_pop r14, r13, r12
    ret

# rdi = path, rsi = buf, rdx = len -> rax = 0 on success or <0
.gas_comdat std_write_file
.globl std_write_file
std_write_file: # asmr-api: in: rdi, rsi, rdx | clobber: rax, rcx, rdx, rsi, rdi, r11 | ret: rax
    movq  $(STD_O_WRONLY | STD_O_CREAT | STD_O_TRUNC), %rcx
    jmp   std_write_file_flags

# rdi = path, rsi = buf, rdx = len -> rax = 0 on success or <0
.gas_comdat std_append_file
.globl std_append_file
std_append_file: # asmr-api: in: rdi, rsi, rdx | clobber: rax, rcx, rdx, rsi, rdi, r11 | ret: rax
    movq  $(STD_O_WRONLY | STD_O_CREAT | STD_O_APPEND), %rcx
    jmp   std_write_file_flags

# rdi = path -> rax = 1 if exists else 0
.gas_comdat std_file_exists
.globl std_file_exists
std_file_exists: # asmr-api: in: rdi | clobber: rax, rcx, rsi, r11 | ret: rax
    subq  $152, %rsp
    movq  $STD_SYS_STAT, %rax
    movq  %rsp, %rsi
    syscall
    addq  $152, %rsp
    testq %rax, %rax
    sete  %al
    movzbl %al, %eax
    ret

# rdi = path -> creates directory and all missing parents (mkdir -p)
.gas_comdat std_mkdir_p
.globl std_mkdir_p
std_mkdir_p:
    gas_push r12, r13
    subq  $1024, %rsp
    movq  %rdi, %rsi
    movq  %rsp, %rdi
    call  mem_strcpy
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
    linux_syscall2 $STD_SYS_MKDIR, %r12, $0755
    movb   $'/', (%r13)
11:
    incq   %r13
    jmp    1b
2:
    linux_syscall2 $STD_SYS_MKDIR, %r12, $0755
    xorq   %rax, %rax
    addq   $1024, %rsp
    gas_pop r13, r12
    ret

# rdi = src_path, rsi = dst_path -> hardlink (unlink+link), fallback to copy on EXDEV
.gas_comdat std_hardlink_or_copy
.globl std_hardlink_or_copy
std_hardlink_or_copy:
    gas_push r12, r13, r14, r15
    movq  %rdi, %r12
    movq  %rsi, %r13
    # remove existing dst
    linux_syscall1 $STD_SYS_UNLINK, %r13
    # try hardlink
    linux_syscall2 $STD_SYS_LINK, %r12, %r13
    testq %rax, %rax
    jz    3f
    # fallback: copy via 8KB stack buffer
    xorq  %rdx, %rdx
    linux_syscall2 $STD_SYS_OPEN, %r12, $STD_O_RDONLY
    testq %rax, %rax
    jl    3f
    movq  %rax, %r14
    linux_syscall3 $STD_SYS_OPEN, %r13, $(STD_O_WRONLY | STD_O_CREAT | STD_O_TRUNC), $0644
    testq %rax, %rax
    jl    2f
    movq  %rax, %r15
    subq  $4096, %rsp
1:
    linux_syscall3 $STD_SYS_READ, %r14, %rsp, $4096
    testq %rax, %rax
    jle   11f
    movq  %r15, %rdi
    movq  %rsp, %rsi
    movq  %rax, %rdx
    call  std_write_all
    jmp   1b
11:
    addq  $4096, %rsp
    linux_syscall1 $STD_SYS_CLOSE, %r15
2:
    linux_syscall1 $STD_SYS_CLOSE, %r14
    xorq  %rax, %rax
3:
    gas_pop r15, r14, r13, r12
    ret

# rdi = size -> rax = anonymous mmap pointer (or 0 on failure)
.gas_comdat std_alloc
.globl std_alloc
std_alloc: # asmr-api: in: rdi | clobber: rax, rcx, rdx, rsi, rdi, r8, r9, r10, r11 | ret: rax
    movq  %rdi, %rsi
    gas_mmap_rw %rsi
    cmpq  $-4095, %rax
    jb    1f
    xorq  %rax, %rax
1:
    ret

# Keep suffix tests independent of the recursive walker.
.gas_rodata_comdat std_is_asm_file
.Lstd_ext_s:      .asciz ".s"
.Lstd_ext_inc:    .asciz ".inc"

.gas_rodata_comdat std_walk_asm
.Lstd_skip_git:   .asciz ".git"
.Lstd_skip_asmr:  .asciz ".asmr"
.Lstd_skip_tgt:   .asciz "target"
.Lstd_skip_ag:    .asciz ".agents"
.Lstd_slash:      .asciz "/"

# rdi = path -> rax = 1 if ends with ".s" or ".inc" else 0
.gas_comdat std_is_asm_file
.globl std_is_asm_file
std_is_asm_file:
    gas_push rbx
    movq  %rdi, %rbx
    leaq  .Lstd_ext_s(%rip), %rsi
    call  mem_ends_with
    testl %eax, %eax
    jnz   1f
    movq  %rbx, %rdi
    leaq  .Lstd_ext_inc(%rip), %rsi
    call  mem_ends_with
1:
    gas_pop rbx
    ret

# rdi = path (file or dir), rsi = callback fn(const char *path)
# Recursively walks directories skipping . / .. / .git / .asmr / target / .agents,
# invoking callback for every .s / .inc file.
.gas_comdat std_walk_asm
.globl std_walk_asm
std_walk_asm:
    gas_push rbp
    movq  %rsp, %rbp
    gas_push rbx, r12, r13, r14, r15
    subq  $4616, %rsp              # [0..4095]=dirent buf, [4096..4607]=child path
    movq  %rdi, %r12               # dir/file path
    movq  %rsi, %r13               # callback

    movq  $STD_SYS_OPENAT, %rax
    movq  $-100, %rdi
    movq  %r12, %rsi
    movq  $(STD_O_RDONLY | STD_O_DIRECTORY), %rdx
    xorq  %r10, %r10
    syscall
    testq %rax, %rax
    jge   1f
    # Not a directory -> if regular .s/.inc file, invoke callback directly
    movq  %r12, %rdi
    call  std_is_asm_file
    testl %eax, %eax
    jz    9f
    movq  %r12, %rdi
    call  *%r13
    jmp   9f
1:
    movq  %rax, %r14               # dir fd
2:
    linux_syscall3 $STD_SYS_GETDENTS64, %r14, %rsp, $4096
    testq %rax, %rax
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
    gas_push rax, rdx, rdi         # save d_reclen, d_type, d_name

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
    .irp entry, git, asmr, tgt, ag
        movq  (%rsp), %rdi
        leaq  .Lstd_skip_\entry(%rip), %rsi
        call  mem_streq
        testl %eax, %eax
        jnz   7f
    .endr

    # Build the child path using the returned terminator.
    leaq  4120(%rsp), %rdi
    movq  %r12, %rsi
    call  mem_strcpy
    movq  %rax, %rdi
    leaq  .Lstd_slash(%rip), %rsi
    call  mem_strcpy
    movq  %rax, %rdi
    movq  (%rsp), %rsi
    call  mem_strcpy

    movq  8(%rsp), %rdx            # d_type
    cmpq  $4, %rdx                 # DT_DIR
    je    5f
    cmpq  $8, %rdx                 # DT_REG
    je    6f
    testq %rdx, %rdx                 # DT_UNKNOWN
    jne   7f
6:
    movq  (%rsp), %rdi
    call  std_is_asm_file
    testl %eax, %eax
    jz    7f
    leaq  4120(%rsp), %rdi
    call  *%r13
    jmp   7f
5:
    leaq  4120(%rsp), %rdi
    movq  %r13, %rsi
    call  std_walk_asm
7:
    gas_pop rdi, rdx, rax
    addq  %rax, %rbx
    jmp   3b
8:
    linux_syscall1 $STD_SYS_CLOSE, %r14
9:
    addq  $4616, %rsp
    gas_pop r15, r14, r13, r12, rbx, rbp
    ret

.text
.endif
