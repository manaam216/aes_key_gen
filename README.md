# Gemns™ AES-128 Key Generator

A small offline utility to generate cryptographically secure 16-byte
(AES-128) keys.

The tool uses the operating system's secure random number generator and
**does not store, transmit, or log any keys**.

------------------------------------------------------------------------

## Features

-   Generates random 128-bit encryption keys
-   Uses Windows cryptographic API (CSPRNG)
-   No internet access required
-   No installation required
-   Copy to clipboard support
-   Human-readable output
-   Each run produces a unique key

------------------------------------------------------------------------

## Security

The application generates keys using the Windows secure random provider:

**Windows CryptoAPI (`CryptGenRandom`)**

This is backed by the OS entropy pool and suitable for cryptographic
usage.

The program:

-   Does NOT connect to the network
-   Does NOT save keys to disk
-   Does NOT cache previous keys
-   Does NOT send telemetry
-   Only operates in memory

You may verify this by reviewing the included source code.

------------------------------------------------------------------------

## How to Use

1.  Run `GemnsKeyGen.exe`
2.  Click **Generate**
3.  Copy the key using **Copy**
4.  Paste into your provisioning system

------------------------------------------------------------------------

## Output Format

The generated key is a 16-byte AES-128 key displayed as decimal bytes:

Example:

    23 198 4 77 255 16 91 0 34 199 8 63 144 2 17 90

This can be directly used in firmware:

``` c
uint8_t key[16] = {23,198,4,77,255,16,91,0,34,199,8,63,144,2,17,90};
```

------------------------------------------------------------------------

## Building from Source

### Requirements

-   Windows
-   C compiler (MSVC or MinGW)
-   `keygen.c`
-   `keygen.rc`
-   `icon.ico`

------------------------------------------------------------------------

### Build using MSVC (Visual Studio)

Open **Developer Command Prompt for VS** and run:

``` bat
rc keygen.rc
cl /O2 /MT keygen.c keygen.res user32.lib gdi32.lib advapi32.lib
```

Output:

    keygen.exe

------------------------------------------------------------------------

### Build using MinGW-w64

``` bash
windres keygen.rc keygen.o
gcc keygen.c keygen.o -O2 -s -o GemnsKeyGen.exe -ladvapi32 -luser32 -lgdi32 -mwindows
```

------------------------------------------------------------------------

## Disclaimer

This tool is intended for provisioning and development use.\
The user is responsible for safe storage and handling of generated keys.

© 2026 Gemns
