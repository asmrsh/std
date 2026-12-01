# std/mem.inc — Memory, string, and integer facade over mem (x86_64 GAS)
# Namespace prefix: std_

.ifndef STD_MEM_INC
.equ STD_MEM_INC, 1

.include "mem/mem.inc"

.section .text.std_strlen,"axG",@progbits,std_strlen,comdat
.globl std_strlen
std_strlen:
    jmp  mem_strlen

.section .text.std_memcpy,"axG",@progbits,std_memcpy,comdat
.globl std_memcpy
std_memcpy:
    jmp  mem_memcpy

.section .text.std_memset,"axG",@progbits,std_memset,comdat
.globl std_memset
std_memset:
    jmp  mem_memset

.section .text.std_streq,"axG",@progbits,std_streq,comdat
.globl std_streq
std_streq:
    jmp  mem_streq

.section .text.std_starts_with,"axG",@progbits,std_starts_with,comdat
.globl std_starts_with
std_starts_with:
    jmp  mem_starts_with

.section .text.std_ends_with,"axG",@progbits,std_ends_with,comdat
.globl std_ends_with
std_ends_with:
    jmp  mem_ends_with

.section .text.std_contains_ci,"axG",@progbits,std_contains_ci,comdat
.globl std_contains_ci
std_contains_ci:
    jmp  mem_contains_ci

.section .text.std_strcpy,"axG",@progbits,std_strcpy,comdat
.globl std_strcpy
std_strcpy:
    jmp  mem_strcpy

.section .text.std_strcat,"axG",@progbits,std_strcat,comdat
.globl std_strcat
std_strcat:
    jmp  mem_strcat

.section .text.std_u64_to_dec,"axG",@progbits,std_u64_to_dec,comdat
.globl std_u64_to_dec
std_u64_to_dec:
    jmp  mem_u64_to_dec

.text
.endif
