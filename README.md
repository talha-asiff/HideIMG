# HideIMG

HideIMG is a small C command-line program that hides an ASCII text string inside the pixel data of a 24-bit BMP image and reads it back later.

## How it works

The program treats the first 54 bytes of a BMP file as the bitmap header and leaves that header unchanged. It then processes the image as RGB pixel groups:

- A text string supplied at the command line is read as `argv[2]`.
- The length marker is stored in the **green channel** of the first pixel.
- Text characters are stored as byte values in the **red channel** of subsequent pixels.
- The blue channel is copied unchanged.

To extract the hidden text, the program reads the 54-byte header, reads the length marker from the first pixel's green channel, and prints the corresponding characters from the red channels.

The red channel is used for encoding and the green channel is used as a marker only. Other image metadata and blue-channel values are retained.

## Requirements

- A C compiler, such as GCC or Clang
- A Windows or Unix-like command-line environment

## Build

From the project directory:

```sh
gcc main.c -o hideImg.exe
```

On Unix-like systems, the executable name can omit `.exe`:

```sh
gcc main.c -o hideImg
```

A prebuilt executable is also included at `output/main.exe`.

## Usage

### Hide text in an image

Provide the BMP image path and the text to hide as two arguments:

```sh
hideImg.exe input.bmp "Text to hide"
```

The encoded copy is written as `HideIMG.bmp` in the directory from which the command is run.

### Extract hidden text

Provide only the encoded BMP image path:

```sh
hideImg.exe HideIMG.bmp
```

The extracted text is printed to standard output.

## Example

```sh
hideImg.exe output/image.bmp "HELLO"
hideImg.exe HideIMG.bmp
```

Example extraction output:

```text
DATA : HELLO
```

## File layout

```text
main.c                         C source code
output/main.exe                Prebuilt executable
output/image.bmp               Example cover image
output/image2.bmp              Additional example image
output/HideIMG.bmp             Example encoded output
output/HideIMG generated image.bmp
                               Example encoded image
logo.png                       Project/brand image
linkedinP1.png                 Project-related image
linkedinP2.png                 Project-related image
```

## Input and output format

- The implementation uses a fixed 54-byte BMP header.
- It reads and writes pixels as **24-bit RGB** data (one byte each for red, green, and blue).
- BMP padding bytes are not specially handled. This is designed for the included 24-bit unpadded BMP files.
- Opening a BMP by file extension does not validate the file format or BMP header.
- The sample executable and source operate on BMP files, despite the usage text mentioning PNG.

## Limitations

- This is basic steganography, not encryption. It is not secure against inspection or conversion to another format.
- Re-saving or converting the image can alter pixel values and destroy hidden data.
- The current source does not support checking that the cover image has enough pixels.
- The source intended to limit text to 50 characters, but it currently checks `sizeof(str)` instead of the actual string length. It should use `strlen(str)` with `<string.h>` for a correct length check.
- Text outside the 7-bit ASCII range may not be represented reliably.

## Security note

Do not use HideIMG to protect sensitive data by itself. Anyone who can identify the encoding can recover the text. For sensitive information, use established encryption before hiding the ciphertext.
