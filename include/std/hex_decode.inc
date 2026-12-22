# SysV x86_64: src, hex_len, dst, capacity, allow_uppercase (0 or 1).
# Returns number of bytes; -1 malformed/mode, -2 insufficient capacity.
# On error dst is untouched. src/dst must be disjoint or exactly in-place.
.ifndef STD_HEX_DECODE_INC
.equ STD_HEX_DECODE_INC, 1
.macro std_hex_decode_nibble
    lea -48(%r11),%eax
    cmp $9,%eax
    jbe .Lstd_hex_decode_digit\@
    test %r8d,%r8d
    jz .Lstd_hex_decode_lower\@
    or $32,%r11d
.Lstd_hex_decode_lower\@:
    lea -97(%r11),%eax
    cmp $5,%eax
    ja .Lstd_hex_decode_bad
    add $10,%eax
.Lstd_hex_decode_digit\@:
.endm
.pushsection .text.std_hex_decode,"axG",@progbits,std_hex_decode,comdat
.globl std_hex_decode
.type std_hex_decode,@function
std_hex_decode: # asmr-api: in: rdi, rsi, rdx, rcx, r8 | clobber: rax, rcx, r9, r10, r11 | ret: rax
    cmp $1,%r8d
    ja .Lstd_hex_decode_bad
    test $1,%rsi
    jnz .Lstd_hex_decode_bad
    mov %rsi,%r9
    shr %r9
    cmp %rcx,%r9
    ja .Lstd_hex_decode_capacity
    xor %r10d,%r10d
.Lstd_hex_decode_validate:
    cmp %rsi,%r10
    jae .Lstd_hex_decode_valid
    movzbl (%rdi,%r10),%r11d
    std_hex_decode_nibble
    inc %r10
    jmp .Lstd_hex_decode_validate
.Lstd_hex_decode_valid:
    xor %r10d,%r10d
.Lstd_hex_decode_next:
    cmp %rsi,%r10
    jae .Lstd_hex_decode_done
    movzbl (%rdi,%r10),%r11d
    std_hex_decode_nibble
    shl $4,%eax
    mov %eax,%ecx
    movzbl 1(%rdi,%r10),%r11d
    std_hex_decode_nibble
    or %ecx,%eax
    mov %r10,%r11
    shr %r11
    mov %al,(%rdx,%r11)
    add $2,%r10
    jmp .Lstd_hex_decode_next
.Lstd_hex_decode_done:
    mov %r9,%rax
    ret
.Lstd_hex_decode_bad:
    mov $-1,%rax
    ret
.Lstd_hex_decode_capacity:
    mov $-2,%rax
    ret
.size std_hex_decode,.-std_hex_decode
.popsection
.purgem std_hex_decode_nibble
.endif
