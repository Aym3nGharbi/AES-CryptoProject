![AES Crypto Project banner](assets/banner.svg)

# AES Crypto Project

**An educational C project exploring AES-128-CBC, classical ciphers and functional testing.**

![C](https://img.shields.io/badge/Language-C-2563EB) ![AES](https://img.shields.io/badge/Cipher-AES--128-087F8C) ![CBC](https://img.shields.io/badge/Mode-CBC-146257) ![Tests](https://img.shields.io/badge/Tests-NIST_vectors-475569)

[Overview](#overview) · [Cryptographic design](#cryptographic-design) · [Build and run](#build-and-run) · [Tests](#tests) · [Security limitations](#security-limitations)

## Overview

This project combines three small command-line exercises: an AES-128-CBC encryption and decryption demonstration, a Caesar cipher, and a letter-frequency analysis program. It explores block processing, padding, text handling and validation in C.

## Cryptographic design

The AES demo accepts a line of text, applies PKCS#7 padding, encrypts 16-byte blocks in CBC mode and decrypts the result. A 16-byte key and initialization vector (IV) are hard-coded for demonstration. The bundled AES header updates the chaining state between blocks. The demo prints ciphertext as hexadecimal and the recovered text.

```mermaid
flowchart LR
    A[Text input] --> B[PKCS#7 padding]
    B --> C[AES-128 CBC encryption]
    K[Example key and IV] --> C
    C --> D[Ciphertext blocks]
    D --> E[AES-128 CBC decryption]
    K --> E
    E --> F[Validate padding]
    F --> G[Recovered text]
```

The included AES implementation is derived from [halloweeks/AES-128-CBC](https://github.com/halloweeks/AES-128-CBC); its MIT copyright and permission notice are in [licenses/AES-128-CBC-MIT.txt](licenses/AES-128-CBC-MIT.txt). The repository's header was nearly identical to that upstream header before the attribution and warning cleanup; the relationship and notice apply to this component, not an assumed license for the entire project.

## Build and run

A C11 compiler is required. The commands below were tested with GCC 13.2 on Windows PowerShell. Python 3 is needed only for the CLI smoke tests. No external cryptography library is linked.

```powershell
New-Item -ItemType Directory -Force build | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -I include src/cryptoAES.c -o build/aes_demo.exe
gcc -std=c11 -Wall -Wextra -Wpedantic src/cryptographie.c -o build/caesar.exe
gcc -std=c11 -Wall -Wextra -Wpedantic src/frequency_analysis.c -o build/frequency_analysis.exe
gcc -std=c11 -Wall -Wextra -Wpedantic -I include tests/test_aes.c -o build/test_aes.exe
```

Try the AES demonstration with synthetic text:

```powershell
"Hello AES!" | .\build\aes_demo.exe
```

The AES interface reads one line into a 128-byte buffer, so use at most 127 input bytes; longer input is truncated. The Caesar and frequency exercises are interactive: run `.\build\caesar.exe` or `.\build\frequency_analysis.exe` and follow their prompts.

## Tests

```powershell
.\build\test_aes.exe
python tests/test_cli.py
```

| Check | Observed result |
| --- | --- |
| FIPS 197 AES-128 single-block encryption and decryption, using a zero IV | Pass |
| SP 800-38A AES-128-CBC encryption and decryption, two blocks | Pass |
| PKCS#7 round trips at 0, 1, 15, 16, 17 and 127 bytes | Pass |
| Invalid, empty and non-block-length padding cases | Pass |
| Synthetic CLI checks for AES, Caesar and short frequency input | Pass |

These are targeted functional tests, not a complete conformance, security or side-channel assessment. The NIST block vector uses a zero IV to exercise the first block through the CBC interface.

## Repository structure

```text
src/                 Three interactive demonstrations
include/             AES-128-CBC header
licenses/            Third-party AES component license
tests/               NIST vector and CLI tests
assets/banner.svg    Portfolio banner
```

## Security limitations

- This is educational code, not a production cryptographic library. CBC provides confidentiality only; the demo has no authentication or integrity protection.
- The example key and IV are fixed and public. Never use them for real data; CBC requires an appropriately generated unpredictable IV and secure key management.
- AES uses lookup tables and has not been assessed for timing or other side channels. The implementation assumes 32-bit `unsigned int`.
- The programs are text-oriented rather than general binary-file tools. The frequency exercise is a simple teaching example, not a validated analysis tool.
- For real applications, use a maintained cryptographic library with authenticated encryption and appropriate key management.

## References

- [NIST FIPS 197: Advanced Encryption Standard](https://doi.org/10.6028/NIST.FIPS.197-upd1)
- [NIST SP 800-38A: Block Cipher Modes of Operation](https://doi.org/10.6028/NIST.SP.800-38A)
- [AES-128-CBC upstream component](https://github.com/halloweeks/AES-128-CBC/tree/23d7a96720f4ee04e50378a64557d560b39cecab)
