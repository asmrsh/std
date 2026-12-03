# std/mem.inc — Memory, string, and integer facade over mem (x86_64 GAS)
# Namespace prefix: std_

.ifndef STD_MEM_INC
.equ STD_MEM_INC, 1

.include "gas-macros/elf.inc"

.include "mem/mem.inc"

.gas_comdat std_strlen
.globl std_strlen
std_strlen:
    jmp  mem_strlen

.gas_comdat std_memcpy
.globl std_memcpy
std_memcpy:
    jmp  mem_memcpy

.gas_comdat std_memset
.globl std_memset
std_memset:
    jmp  mem_memset

.gas_comdat std_streq
.globl std_streq
std_streq:
    jmp  mem_streq

.gas_comdat std_starts_with
.globl std_starts_with
std_starts_with:
    jmp  mem_starts_with

.gas_comdat std_ends_with
.globl std_ends_with
std_ends_with:
    jmp  mem_ends_with

.gas_comdat std_contains_ci
.globl std_contains_ci
std_contains_ci:
    jmp  mem_contains_ci

.gas_comdat std_strcpy
.globl std_strcpy
std_strcpy:
    jmp  mem_strcpy

.gas_comdat std_strcat
.globl std_strcat
std_strcat:
    jmp  mem_strcat

.gas_comdat std_u64_to_dec
.globl std_u64_to_dec
std_u64_to_dec:
    jmp  mem_u64_to_dec

.text
.endif
