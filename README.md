# LSB Image Steganography in C

A command-line application written in C that hides secret text files inside 24-bit uncompressed `.bmp` images and extracts them losslessly
using **Least Significant Bit (LSB) manipulation**.

## 📌 Overview

Digital steganography conceals sensitive information within an ordinary, non-secret cover file so that the presence of the hidden data is 
imperceptible to the human eye. This tool modifies the least significant bit of each RGB pixel byte in a BMP image to embed a magic string
signature, secret file extension, secret file size, and the secret payload itself.

## ✨ Features

* **Lossless Encoding:** Embeds `.txt` (or other small files) into `.bmp` images without noticeable visual distortion.
**Accurate Decoding:** Extracts hidden files cleanly using a magic string verification header.
* **Capacity Validation:** Automatically verifies whether the cover `.bmp` image has enough pixel capacity to hold the secret file and
metadata before encoding.
* **CLI-Driven Interface:** Supports command-line flags (`-e` for encoding, `-d` for decoding) with optional output filenames.

## 🛠️ Tech Stack & Concepts

* **Language:** C (C99/C11)
* **Compiler:** GCC
* **Core Concepts:** Bitwise Operations, File I/O (`fseek`, `fread`, `fwrite`), BMP Header Parsing, Command-Line Argument Parsing
*  (`argc`/`argv`), Modular Programming.

## 📂 Project Structure

```text
├── src/
│   ├── main.c       # Entry point and CLI argument routing
│   ├── encode.c     # LSB encoding logic and BMP header copying
│   ├── encode.h     # Encoding structures and function prototypes
│   ├── decode.c     # LSB extraction and file reconstruction logic
│   ├── decode.h     # Decoding structures and function prototypes
│   ├── common.h     # Shared constants (e.g., Magic String)
│   └── types.h      # Custom data types and status enums
└── samples/
    ├── beautiful.bmp # Sample 24-bit cover image
    └── secret.txt    # Sample secret payload
```

## 🚀 Getting Started

### Prerequisites

* GCC compiler installed on Linux, macOS, or Windows (MinGW/WSL).

### Compilation

Compile all `.c` source files into an executable:

```bash
gcc src/*.c -o stego
```

## 💻 Usage

### 1. Encoding (Hiding Data)

Hide a secret file inside a cover `.bmp` image:

```bash
./stego -e <cover_image.bmp> <secret_file.txt> [output_stego_image.bmp]
```

* **`-e`**: Flag to enable encoding mode.
* **`cover_image.bmp`**: Source 24-bit BMP image.
* **`secret_file.txt`**: The secret file to embed.
* **`output_stego_image.bmp`** *(Optional)*: Name of the output image (defaults to `stego_img.bmp` if omitted).

**Example:**
```bash
./stego -e samples/beautiful.bmp samples/secret.txt stego_output.bmp
```

### 2. Decoding (Extracting Data)

Extract the hidden file from an encoded `.bmp` image:

```bash
./stego -d <stego_image.bmp> [output_secret_name]
```

* **`-d`**: Flag to enable decoding mode.
* **`stego_image.bmp`**: The encoded BMP image containing hidden data.
* **`output_secret_name`** *(Optional)*: Base name for the extracted file (defaults to `decoded_secret` with its original extension).

**Example:**
```bash
./stego -d stego_output.bmp decoded_secret
```

## 🧠 How It Works

1. **Header Preservation:** Copies the first 54 bytes (BMP header) directly from the source image to the output image so image viewers
can still read the file normally.
2. **Metadata Embedding:** Encodes a predefined **Magic String** (to verify if an image contains hidden data during decoding), followed
by the secret file's extension size, extension string, and file size.
3. **Bit-Level Substitution:** Clears the LSB of each image byte (`image_byte & 0xFE`) and sets it to the corresponding bit of the secret
data (`(secret_byte >> i) & 1`).
4. **Tail Copying:** Copies all remaining unmodified image bytes after the payload to maintain the exact original file size.
