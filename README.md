# LSB Image Steganography

A C implementation of the **Least Significant Bit (LSB)** technique for hiding a secret text file inside a 24-bit BMP image and extracting it again.

Changing the last bit of a pixel byte alters its value by at most 1, so the picture looks identical to the eye. The project is small, modular and works at the bit level, which makes it a good way to learn file handling, bitwise operations and structures in C.

## Features

- Encode a `.txt` secret file into a BMP image, and decode it back to a text file
- The stego image looks the same as the original, because each pixel byte changes by at most 1
- Capacity check before anything is written, so a secret that does not fit is refused
- The image describes its own contents: a magic string, the extension and the size of the secret are hidden with the data
- Detects an image with no hidden data and stops with a clear message
- Output file naming when decoding: the extension always comes from the hidden data, so a wrong extension typed by the user is corrected
- Modular design: encoding and decoding are separate modules with mirrored steps
- Step-by-step status messages in the console

## How It Works

A BMP file is a **54-byte header** followed by pixel bytes. Every pixel byte can carry one hidden bit in its last position:

- 1 character is 8 bits, so it needs **8** image bytes
- 1 number (an `int`) is 32 bits, so it needs **32** image bytes

The header is copied unchanged, and then five items are hidden in a fixed order. The decoder reads the same layout in the same order, so it never has to search for anything.

| Order | Hidden item | Image bytes used | Example | Byte range |
| --- | --- | --- | --- | --- |
| 1 | Magic string | 16 | `#*` | 54 to 69 |
| 2 | Size of the extension | 32 | 4 | 70 to 101 |
| 3 | The extension | 8 per character | `.txt` | 102 to 133 |
| 4 | Size of the secret file | 32 | 25 | 134 to 165 |
| 5 | The secret data | 8 per character | 25 characters | 166 to 365 |

The rest of the image is copied unchanged.

**Hiding one bit (encode):**

```c
image_byte = (image_byte & 0xFE) | bit;      // clear the last bit, then put the secret bit there
```

**Recovering one bit (decode):**

```c
bit = image_byte & 1;                        // keep only the last bit
character = character | (bit << i);          // place it at position i of the character
```

**Worked example.** The character `#` is `0010 0011`. Its bits are taken from the right end and written into the last bit of the first 8 bytes after the header:

```
before:  01 01 01 03 03 03 03 05
bits:     1  1  0  0  0  1  0  0
after:   01 01 00 02 02 03 02 04
```

Decoding reads only the last bit of each of those 8 bytes (`1 1 0 0 0 1 0 0`) and puts them back at positions 0 to 7, which rebuilds `0010 0011`, the character `#`.

**Capacity.** After the header, the image must have more bytes than:

```
16 + 32 + (extension length x 8) + 32 + (secret size x 8)
```

### Encoding flow

```mermaid
flowchart LR
    A["source.bmp + secret.txt"] --> B["Check capacity"]
    B --> C["Copy 54-byte header"]
    C --> D["Hide magic string"]
    D --> E["Hide extension size and extension"]
    E --> F["Hide secret size and secret data"]
    F --> G["Copy rest of the image"]
    G --> H["stego.bmp"]
```

### Decoding flow

```mermaid
flowchart LR
    A["stego.bmp"] --> B["Skip 54-byte header"]
    B --> C["Read magic string"]
    C -->|matches| D["Read extension size and extension"]
    C -->|does not match| X["Stop: no hidden data"]
    D --> E["Decide output file name"]
    E --> F["Read secret size and secret data"]
    F --> G["Write the output file"]
```

## Project Structure

```
.
├── common.h         MAGIC_STRING macro shared by encode and decode
├── types.h          uint, Status and OperationType
├── encode.h         EncodeInfo structure and encode prototypes
├── encode.c         encoding functions
├── decode.h         DecodeInfo structure and decode prototypes
├── decode.c         decoding functions
├── test_encode.c    main(): argument checks, then encode or decode
├── beautiful.bmp    sample cover image (1024 x 768, 24-bit)
├── secret.txt       sample secret message
└── README.md
```

**Design notes**

- `EncodeInfo` and `DecodeInfo` each hold the file names, file pointers and decoded values for one run, and every function receives a pointer to the same structure.
- Every step returns a `Status` (`e_success` or `e_failure`). The steps are nested, so the first failure stops the whole run.
- Encoding and decoding use the same step order. Shared helpers do the bit work: `encode_data_to_image` and `decode_data_from_image` handle characters, and the `_int_` helpers handle numbers.

## Compilation

```
gcc *.c
```

This produces `a.out`.

## Usage

### Encoding

```
./a.out -e <source.bmp> <secret.txt> [stego.bmp]
```

```
./a.out -e beautiful.bmp secret.txt
./a.out -e beautiful.bmp secret.txt stego.bmp
```

If the output image name is not given, the stego image is saved as `default.bmp`.

### Decoding

```
./a.out -d <stego.bmp> [output file]
```

```
./a.out -d default.bmp
./a.out -d default.bmp out.txt
./a.out -d default.bmp out.csv
```

The extension of the output file always comes from the hidden data. The name comes from what the user typed, or a default name if nothing was typed:

| Typed after the image name | Output file |
| --- | --- |
| nothing | `default.txt` |
| `out.txt` (same extension as the hidden one) | `out.txt` |
| `out.csv` (different extension) | `out.txt` |
| `out` (no extension) | `out.txt` |

## Example

```
$ ./a.out -e beautiful.bmp secret.txt
Selected Encoding
Read and validate Success
Open files Successful
width = 1024
height = 768
Image Size : 2359296
Secret file size : 25
Check capacity Successful
Copy bmp header successful
Encode magic string Successful
Encode extn size Successful
Encode extn Successful
Encode secret file size Successful
Encode secret file data Successful
Copy remaining data Successful
Encoding successful

$ ./a.out -d default.bmp
Selected Decoding
Read and validate Success
Open files Successful
Decoded magic string Successful
Decoded extn size Successful
extn size = 4
Decoded extn Successful
extn = .txt
Decoded secret file size Successful
size = 25
Decoded secret file data Successful
Decoding successful
```

**Verify that the secret came back unchanged:**

```
$ diff secret.txt default.txt
```

`diff` prints nothing when the two files are identical.

**Look at the changed bytes yourself:**

```
$ hd -s 54 -n 8 beautiful.bmp      # 01 01 01 03 03 03 03 05
$ hd -s 54 -n 8 default.bmp        # 01 01 00 02 02 03 02 04
```

## Validation and Error Handling

| Situation | What the program does |
| --- | --- |
| no option, or fewer arguments than needed | prints an error and stops |
| an option other than `-e` or `-d` | prints `Invalid Option` |
| image name without `.bmp`, or secret name without `.txt` | `Read and validate Failure` |
| a file cannot be opened | prints the system error and the file name, then stops |
| image too small for the secret | the capacity check fails and encoding stops |
| image with no hidden data, such as the original `beautiful.bmp` | prints `ERROR: this picture has no hidden data`, then `Decoding failed`, and no output file is created |

```
$ ./a.out -d beautiful.bmp
Selected Decoding
Read and validate Success
Open files Successful
ERROR: this picture has no hidden data
Decoding failed
```

## Requirements

- GCC or any C compiler
- An uncompressed 24-bit BMP image
- Tested on Ubuntu (WSL) with GCC. Any Linux terminal should work
