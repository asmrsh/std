# asmr-std/mem.inc — Memory, string, and integer facade over asm-mem (x86_64 GAS)
# Namespace prefix: asmr_std_

.ifndef ASMR_STD_MEM_INC
.equ ASMR_STD_MEM_INC, 1

.include "asm-mem/mem.inc"

.section .text.asmr_std_strlen,"axG",@progbits,asmr_std_strlen,comdat
.globl asmr_std_strlen
asmr_std_strlen:
    jmp  asm_mem_strlen

.section .text.asmr_std_memcpy,"axG",@progbits,asmr_std_memcpy,comdat
.globl asmr_std_memcpy
asmr_std_memcpy:
    jmp  asm_mem_memcpy

.section .text.asmr_std_memset,"axG",@progbits,asmr_std_memset,comdat
.globl asmr_std_memset
asmr_std_memset:
    jmp  asm_mem_memset

.section .text.asmr_std_streq,"axG",@progbits,asmr_std_streq,comdat
.globl asmr_std_streq
asmr_std_streq:
    jmp  asm_mem_streq

.section .text.asmr_std_starts_with,"axG",@progbits,asmr_std_starts_with,comdat
.globl asmr_std_starts_with
asmr_std_starts_with:
    jmp  asm_mem_starts_with

.section .text.asmr_std_ends_with,"axG",@progbits,asmr_std_ends_with,comdat
.globl asmr_std_ends_with
asmr_std_ends_with:
    jmp  asm_mem_ends_with

.section .text.asmr_std_contains_ci,"axG",@progbits,asmr_std_contains_ci,comdat
.globl asmr_std_contains_ci
asmr_std_contains_ci:
    jmp  asm_mem_contains_ci

.section .text.asmr_std_strcpy,"axG",@progbits,asmr_std_strcpy,comdat
.globl asmr_std_strcpy
asmr_std_strcpy:
    jmp  asm_mem_strcpy

.section .text.asmr_std_strcat,"axG",@progbits,asmr_std_strcat,comdat
.globl asmr_std_strcat
asmr_std_strcat:
    jmp  asm_mem_strcat

.section .text.asmr_std_u64_to_dec,"axG",@progbits,asmr_std_u64_to_dec,comdat
.globl asmr_std_u64_to_dec
asmr_std_u64_to_dec:
    jmp  asm_mem_u64_to_dec

.text
.endif
