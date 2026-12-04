# std/mem.inc — Memory, string, and integer facade over mem (x86_64 GAS)
# Namespace prefix: std_

.ifndef STD_MEM_INC
.equ STD_MEM_INC, 1

.include "gas-macros/elf.inc"

.include "mem/mem.inc"

.gas_comdat std_strlen
.globl std_strlen
std_strlen: # asmr-api: in: rdi | clobber: rax | ret: rax
    jmp  mem_strlen

.gas_comdat std_memcpy
.globl std_memcpy
std_memcpy: # asmr-api: in: rdi, rsi, rdx | clobber: rax, rcx, rsi, rdi | ret: rax
    jmp  mem_memcpy

.gas_comdat std_memset
.globl std_memset
std_memset: # asmr-api: in: rdi, rsi, rdx | clobber: rax, rcx, rsi, rdi, r8 | ret: rax
    jmp  mem_memset

.gas_comdat std_streq
.globl std_streq
std_streq: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rsi, rdi | ret: rax
    jmp  mem_streq

.gas_comdat std_starts_with
.globl std_starts_with
std_starts_with: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rsi, rdi | ret: rax
    jmp  mem_starts_with

.gas_comdat std_ends_with
.globl std_ends_with
std_ends_with: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rdx, rsi, rdi, r8, r9 | ret: rax
    jmp  mem_ends_with

.gas_comdat std_contains_ci
.globl std_contains_ci
std_contains_ci: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rdi, r8, r9 | ret: rax
    jmp  mem_contains_ci

.gas_comdat std_strcpy
.globl std_strcpy
std_strcpy: # asmr-api: in: rdi, rsi | clobber: rax, rsi, rdi | ret: rax
    jmp  mem_strcpy

.gas_comdat std_strcat
.globl std_strcat
std_strcat: # asmr-api: in: rdi, rsi | clobber: rax, rsi, rdi | ret: rax
    jmp  mem_strcat

.gas_comdat std_u64_to_dec
.globl std_u64_to_dec
std_u64_to_dec: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rdx, rsi, rdi, r8 | ret: rax
    jmp  mem_u64_to_dec

.text
.endif
