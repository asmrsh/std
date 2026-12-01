# asmr-std/mem.inc — Memory, string, and integer utilities (x86_64 GAS, zero libc)
# Namespace prefix: asmr_std_

.ifndef ASMR_STD_MEM_INC
.equ ASMR_STD_MEM_INC, 1

# rdi = const char *s -> rax = length
.section .text.asmr_std_strlen,"axG",@progbits,asmr_std_strlen,comdat
.globl asmr_std_strlen
asmr_std_strlen:
    xorq %rax, %rax
1:
    cmpb $0, (%rdi,%rax,1)
    je   2f
    incq %rax
    jmp  1b
2:
    ret

# rdi = dst, rsi = src, rdx = n -> rax = dst
.section .text.asmr_std_memcpy,"axG",@progbits,asmr_std_memcpy,comdat
.globl asmr_std_memcpy
asmr_std_memcpy:
    movq %rdi, %rax
    movq %rdx, %rcx
    rep  movsb
    ret

# rdi = dst, rsi = byte, rdx = n -> rax = dst
.section .text.asmr_std_memset,"axG",@progbits,asmr_std_memset,comdat
.globl asmr_std_memset
asmr_std_memset:
    movq %rdi, %r8
    movq %rsi, %rax
    movq %rdx, %rcx
    rep  stosb
    movq %r8, %rax
    ret

# rdi = a, rsi = b -> rax = 1 if equal else 0
.section .text.asmr_std_streq,"axG",@progbits,asmr_std_streq,comdat
.globl asmr_std_streq
asmr_std_streq:
1:
    movzbl (%rdi), %eax
    movzbl (%rsi), %ecx
    cmpl   %ecx, %eax
    jne    2f
    testl  %eax, %eax
    jz     3f
    incq   %rdi
    incq   %rsi
    jmp    1b
2:
    xorl   %eax, %eax
    ret
3:
    movl   $1, %eax
    ret

# rdi = s, rsi = prefix -> rax = 1 if s starts with prefix else 0
.section .text.asmr_std_starts_with,"axG",@progbits,asmr_std_starts_with,comdat
.globl asmr_std_starts_with
asmr_std_starts_with:
1:
    movzbl (%rsi), %ecx
    testl  %ecx, %ecx
    jz     3f
    movzbl (%rdi), %eax
    cmpl   %ecx, %eax
    jne    2f
    incq   %rdi
    incq   %rsi
    jmp    1b
2:
    xorl   %eax, %eax
    ret
3:
    movl   $1, %eax
    ret

# rdi = haystack, rsi = needle -> rax = 1 if case-insensitive substring match else 0
.section .text.asmr_std_contains_ci,"axG",@progbits,asmr_std_contains_ci,comdat
.globl asmr_std_contains_ci
asmr_std_contains_ci:
    cmpb $0, (%rsi)
    je   5f
1:
    cmpb $0, (%rdi)
    je   4f
    movq %rdi, %r8
    movq %rsi, %r9
2:
    movzbl (%r9), %ecx
    testl  %ecx, %ecx
    jz     5f
    movzbl (%r8), %eax
    testl  %eax, %eax
    jz     4f
    # lowercase ASCII A-Z
    cmpl   $'A', %eax
    jl     21f
    cmpl   $'Z', %eax
    jg     21f
    addl   $32, %eax
21:
    cmpl   $'A', %ecx
    jl     22f
    cmpl   $'Z', %ecx
    jg     22f
    addl   $32, %ecx
22:
    cmpl   %ecx, %eax
    jne    3f
    incq   %r8
    incq   %r9
    jmp    2b
3:
    incq   %rdi
    jmp    1b
4:
    xorl   %eax, %eax
    ret
5:
    movl   $1, %eax
    ret

# rdi = dst, rsi = src -> rax = ptr to NUL terminator of dst
.section .text.asmr_std_strcpy,"axG",@progbits,asmr_std_strcpy,comdat
.globl asmr_std_strcpy
asmr_std_strcpy:
1:
    movb (%rsi), %al
    movb %al, (%rdi)
    testb %al, %al
    jz   2f
    incq %rdi
    incq %rsi
    jmp  1b
2:
    movq %rdi, %rax
    ret

# rdi = dst, rsi = src -> rax = ptr to NUL terminator of dst
.section .text.asmr_std_strcat,"axG",@progbits,asmr_std_strcat,comdat
.globl asmr_std_strcat
asmr_std_strcat:
1:
    cmpb $0, (%rdi)
    je   2f
    incq %rdi
    jmp  1b
2:
    movb (%rsi), %al
    movb %al, (%rdi)
    testb %al, %al
    jz   3f
    incq %rdi
    incq %rsi
    jmp  2b
3:
    movq %rdi, %rax
    ret

# rdi = u64 value, rsi = out_buf (at least 21 bytes) -> rax = length (NUL terminated)
.section .text.asmr_std_u64_to_dec,"axG",@progbits,asmr_std_u64_to_dec,comdat
.globl asmr_std_u64_to_dec
asmr_std_u64_to_dec:
    pushq %rbx
    subq  $32, %rsp
    movq  %rdi, %rax
    leaq  31(%rsp), %r8
    movb  $0, (%r8)
    xorq  %rcx, %rcx
    movq  $10, %rbx
    testq %rax, %rax
    jnz   1f
    decq  %r8
    movb  $'0', (%r8)
    incq  %rcx
    jmp   2f
1:
    xorq  %rdx, %rdx
    divq  %rbx
    addb  $'0', %dl
    decq  %r8
    movb  %dl, (%r8)
    incq  %rcx
    testq %rax, %rax
    jnz   1b
2:
    movq  %rcx, %rax
    movq  %rsi, %rdi
    movq  %r8, %rsi
    incq  %rcx
    rep   movsb
    addq  $32, %rsp
    popq  %rbx
    ret

.text
.endif
