# `std`

<!-- readmeter:views -->
![README](https://github.com/LIghtJUNction/gh-readmeter/releases/download/portfolio-readmeters/repo-1479767176.gif)![README views (estimated)](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fapi.github.com%2Frepos%2FLIghtJUNction%2Fgh-readmeter%2Freleases%2Fassets%2F872169549&query=%24.download_count&label=README%20%E6%9F%A5%E7%9C%8B%E6%AC%A1%E6%95%B0%EF%BC%88%E4%BC%B0%E7%AE%97%EF%BC%89&style=flat-square&labelColor=24292f&color=087f70)
<!-- /readmeter:views -->

[![Registry](https://img.shields.io/badge/asmr--index-v0.1.0-7c3aed?style=flat-square)](https://asmrsh.github.io/asmr-index)
[![Arch](https://img.shields.io/badge/arch-x86__64-0ea5e9?style=flat-square)](https://github.com/asmrsh/asmr)
[![Assembler](https://img.shields.io/badge/assembler-GAS-10b981?style=flat-square)](https://github.com/asmrsh/asmr)
[![License: MIT](https://img.shields.io/badge/license-MIT-f59e0b?style=flat-square)](LICENSE)

Official standard library for **[asmr](https://github.com/asmrsh/asmr)** — used directly by `asmr` itself during self-hosted builds.

## Included Modules

| Header | Exports | Description |
| --- | --- | --- |
| `std/hash.inc` | `std_fnv1a64_body`, `STD_FNV_*` | 64-bit FNV-1a hashing in x86_64 SysV ABI |
| `std/hex.inc` | `std_hex_encode_body`, `std_hex_rodata` | Branchless lowercase hex encoding |
| `std/syscall.inc` | `std_write`, `std_exit`, `std_transfer_loop`, `STD_SYS_*` | Linux x86_64 syscall constants & macros |
| `std/proc.inc` | `std_wait_pid`, `std_spawn_wait`, `std_spawn_capture` | Process spawning and child status collection |

`std_wait_pid pid, status` takes a PID and a pointer to a 32-bit wait status.
Keep the status operand independent of `%rdi`, which receives the PID first.
The macro leaves the raw kernel result in `%rax`. Check it before reading
the status slot. It is available as a single sparse import, `std::std_wait_pid`,
in releases that export it.

The 0.5.6 development version exports `std::std_transfer_loop` as a standalone
macro. Pass the syscall number and four distinct callee-saved registers for
the file descriptor, buffer, offset and limit. It updates the offset and
jumps to the full-buffer label or the EOF/error label.

## Usage

```bash
asmr add std
```

```gas
.include "std/syscall.inc"

.section .rodata
msg: .ascii "Hello from std!\n"
.equ msg_len, . - msg

.section .text
.globl _start
_start:
    std_write $STD_STDOUT, msg, $msg_len
    std_exit $0
```

## Documentation

[Project documentation](https://asmrsh.github.io/std/) is generated from the package manifest and assembly source. Run `asmr docs` to open the same reference locally.
