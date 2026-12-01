# `asmr-std`

[![Registry](https://img.shields.io/badge/asmr--index-v0.1.0-7c3aed?style=flat-square)](https://lightjunction.github.io/asmr-index)
[![Arch](https://img.shields.io/badge/arch-x86__64-0ea5e9?style=flat-square)](https://github.com/LIghtJUNction/asmr)
[![Assembler](https://img.shields.io/badge/assembler-GAS-10b981?style=flat-square)](https://github.com/LIghtJUNction/asmr)
[![License: MIT](https://img.shields.io/badge/license-MIT-f59e0b?style=flat-square)](LICENSE)

Official standard library for **[asmr](https://github.com/LIghtJUNction/asmr)** — used directly by `asmr` itself during self-hosted builds.

## Included Modules

| Header | Exports | Description |
| --- | --- | --- |
| `asmr-std/hash.inc` | `asmr_std_fnv1a64_body`, `ASMR_STD_FNV_*` | 64-bit FNV-1a hashing in x86_64 SysV ABI |
| `asmr-std/hex.inc` | `asmr_std_hex_encode_body`, `asmr_std_hex_rodata` | Branchless lowercase hex encoding |
| `asmr-std/syscall.inc` | `asmr_std_write`, `asmr_std_exit`, `ASMR_STD_SYS_*` | Linux x86_64 syscall constants & macros |

## Usage

```bash
asmr add asmr-std
```

```gas
.include "asmr-std/syscall.inc"

.section .rodata
msg: .ascii "Hello from asmr-std!\n"
.equ msg_len, . - msg

.section .text
.globl _start
_start:
    asmr_std_write $ASMR_STD_STDOUT, msg, $msg_len
    asmr_std_exit $0
```
