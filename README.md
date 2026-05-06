# Gemns AES-128 Key Generator

A small offline utility to generate deterministic 16-byte (AES-128) keys
from a 4-byte serial number.

The tool derives the same key every time for the same serial number and
does not store, transmit, or log any keys.

------------------------------------------------------------------------

## Features

- Accepts a 4-byte integer serial number
- Generates a deterministic 128-bit encryption key from that serial
- Accepts decimal or `0x` hexadecimal input
- Uses Windows cryptographic API SHA-256
- No internet access required
- No installation required
- Copy to clipboard support
- Human-readable output
- Same serial number always produces the same key

------------------------------------------------------------------------

## Security

The application derives keys using the Windows cryptographic provider:

**Windows CryptoAPI SHA-256 (`CryptHashData`)**

The 4-byte serial number is encoded little-endian, hashed with SHA-256,
and the first 16 bytes of the digest are displayed as the AES-128 key.

The program:

- Does NOT connect to the network
- Does NOT save keys to disk
- Does NOT cache previous keys
- Does NOT send telemetry
- Only operates in memory

You may verify this by reviewing the included source code.

------------------------------------------------------------------------

## How to Use

1. Run `GemnsKeyGen.exe`
2. Enter a serial number from `0` to `4294967295`
3. Click **Generate**
4. Copy the key using **Copy**
5. Paste into your provisioning system

------------------------------------------------------------------------

## Output Format

The generated key is a 16-byte AES-128 key displayed as decimal bytes.
For a given serial number, the output is stable.

Example:

    23 198 4 77 255 16 91 0 34 199 8 63 144 2 17 90

This can be directly used in firmware:

```c
uint8_t key[16] = {23,198,4,77,255,16,91,0,34,199,8,63,144,2,17,90};
```

------------------------------------------------------------------------

## Building from Source

### Requirements

- Windows
- C compiler (MSVC or MinGW)
- `keygen.c`
- `keygen.rc`
- `icons/icon.ico`

------------------------------------------------------------------------

### Build using MSVC (Visual Studio)

Open **Developer Command Prompt for VS** and run:

```bat
rc keygen.rc
cl /O2 /MT keygen.c keygen.res user32.lib gdi32.lib advapi32.lib
```

Output:

    keygen.exe

------------------------------------------------------------------------

### Build using MinGW-w64

```bash
windres keygen.rc keygen.o
gcc keygen.c keygen.o -O2 -s -o GemnsKeyGen.exe -ladvapi32 -luser32 -lgdi32 -mwindows
```

------------------------------------------------------------------------

## Disclaimer

This tool is intended for provisioning and development use.
The user is responsible for safe storage and handling of generated keys.

Copyright 2026 Gemns
