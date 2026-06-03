# Buffer Overflow & Memory Corruption PoC

## Overview
This repository contains a Proof of Concept (PoC) laboratory designed to demonstrate a classic stack-based buffer overflow vulnerability. The project consists of a deliberately vulnerable C++ TCP server and a Python exploit script used to trigger memory corruption.

## Components
* `server.cpp`: A Linux-based TCP server written in C++ that utilizes an unsafe `recv()` function, allowing incoming network data to overflow a fixed 64-byte buffer.
* `crash.py`: A Python exploit script that connects to the target server and delivers a precise byte-payload to smash the stack and overwrite CPU memory registers.

## How to Run the Lab
**1. Compile the vulnerable server (Security flags disabled):**
`g++ server.cpp -o vulnerable_server -fno-stack-protector -z execstack -no-pie`

**2. Run the server inside the debugger:**
`gdb ./vulnerable_server`
*(Type `run` when the GDB prompt appears).*

**3. Trigger the exploit (in a separate terminal):**
`python3 crash.py`

## Debugging & Analysis
The project includes memory analysis using `gdb` and `gef`. By disabling modern compiler protections (ASLR, Stack Canaries), the payload successfully overwrites the Base Pointer (`rbp` with `0x4141414141414141`), demonstrating the foundational mechanics of execution flow hijacking.
