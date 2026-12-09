# LSB-Image---Steganography
Image Steganography Using C Programming and LSB technique
LSB Image Steganography Using C

Project Overview

LSB (Least Significant Bit) Image Steganography is a C programming project that demonstrates how secret information can be hidden inside a 24-bit BMP image using the Least Significant Bit technique.

The project embeds secret file data into image pixel bytes by modifying their least significant bits without significantly changing the visual appearance of the original image.

Project Objectives

- Understand the concept of image steganography.
- Implement data hiding using the LSB technique.
- Perform encoding and decoding operations.
- Gain practical experience with binary file handling in C.

Key Features

- Encode secret files into BMP images.
- Decode and extract hidden information from stego images.
- Store and retrieve secret file extensions and file sizes.
- Perform bitwise operations for LSB manipulation.
- Handle binary data using C file operations.

Technologies & Concepts Used:
1.Programming Language: C
2.Image Format: 24-bit BMP
3.Core Technique: Least Significant Bit (LSB) Steganography
4.C Concepts: Pointers and Structures
5.Bit Manipulation: Bitwise Operators
6.File Handling: Binary File Operations
7.Data Processing: Encoding and Decoding
Project Structure:
LSB-Image-Steganography/
│
├── common.h
├── types.h
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── main.c
│
├── secret.txt
└── README.md
Working Principle:
1. Encoding Process
Read the source BMP image.
Read the secret file.
Embed secret information into the least significant bits of image pixel bytes.
Generate a stego image containing the hidden information.
2. Decoding Process
> Read the stego image.
> Extract the embedded information from the least significant bits.
> Retrieve the original secret file information.
Key Learning Outcomes:
> Improved understanding of C programming.
> Practical experience with pointers and structures.
> Understanding of bitwise operations and binary data manipulation.
> Hands-on experience with file handling.
> Implementation of encoding and decoding techniques.
Author:
1.Developed as part of my Embedded Systems training to strengthen my C programming and practical implementation skills.
Project Repository:
GitHub: LSB Image Steganography Using c 

