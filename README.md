# Image Steganography using LSB Encoding and Decoding in C

## 📌 Project Overview

Image Steganography is a technique used to hide confidential information inside a digital image without creating noticeable changes to the original image.

This project implements **Image Steganography using the Least Significant Bit (LSB) technique** in C. It allows users to encode a secret text file into a BMP image and later retrieve the hidden information through decoding.

The project uses bitwise operations to embed secret data into the least significant bits of image pixel bytes. Since only the least significant bits are modified, the visual appearance of the original image remains almost unchanged.

The application supports both encoding and decoding operations and handles file information such as the secret file's extension and size to ensure accurate data extraction.

## 🎯 Project Objectives

- To understand the working principle of image steganography.
- To implement LSB-based encoding and decoding techniques.
- To hide secret text data inside BMP image files.
- To retrieve the original hidden data without loss.
- To understand file handling and bitwise manipulation in C.
- To preserve the original image properties during the encoding process.

## ⚙️ Features

- **Encoding:** Hides secret text file data inside a BMP image.
- **Decoding:** Extracts the hidden information from the encoded BMP image.
- **Magic String Validation:** Uses a predefined magic string to identify encoded files.
- **File Extension Handling:** Stores and retrieves the secret file extension.
- **File Size Handling:** Encodes the secret file size to determine the amount of data to decode.
- **BMP Header Preservation:** Preserves the original BMP header during encoding.
- **Command-Line Arguments:** Supports encoding and decoding operations through command-line arguments.
- **Input Validation:** Validates arguments and checks the required input files.

## 🧠 Working Principle – LSB Technique

LSB stands for Least Significant Bit. It is the rightmost bit in a binary number and has the smallest contribution to its overall value.

In this project, secret data is embedded into the least significant bits of the BMP image bytes.

For example:

Original image byte:

`10110100`

Secret data bit:

`1`

Modified image byte:

`10110101`

Only the last bit is changed, making the modification nearly invisible to the human eye.

By repeating this process, the secret file can be embedded byte by byte into the image.

## 🔐 Encoding Process

The encoding process involves embedding secret information into a BMP image.

### Steps Involved

1. **Input Validation**
   - Validate command-line arguments.
   - Check the availability and validity of the source BMP image and secret text file.
   - Verify the required file formats.

2. **Open Source Files**
   - Open the BMP image and secret text file.
   - Open the destination image file to store the encoded data.

3. **Copy BMP Header**
   - Read and copy the original BMP header into the destination image.
   - This preserves the image header information.

4. **Magic String Encoding**
   - Encode a predefined magic string into the image.
   - This helps identify whether the image contains hidden information.

5. **Secret File Extension Encoding**
   - Encode the length of the secret file extension.
   - Store the extension information inside the image.

6. **Secret File Size Encoding**
   - Encode the size of the secret text file.
   - This helps determine the exact amount of data to extract during decoding.

7. **Secret Data Encoding**
   - Read the secret file character by character.
   - Convert each character into binary form.
   - Embed its bits into the least significant bits of the image bytes using bitwise operations.

8. **Copy Remaining Image Data**
   - Copy the remaining image data into the destination file.

The final output is an encoded BMP image containing the hidden secret information.

## 🔓 Decoding Process

The decoding process retrieves the hidden information from the encoded BMP image.

### Steps Involved

1. **Input Validation**
   - Validate the command-line arguments.
   - Check the encoded BMP image.

2. **Open Encoded Image**
   - Open the encoded BMP file in read mode.
   - Skip the BMP header to access the encoded image data.

3. **Magic String Decoding**
   - Extract the embedded magic string from the image.
   - Compare it with the predefined magic string to verify the encoded image.

4. **File Extension Decoding**
   - Decode the length of the secret file extension.
   - Retrieve the original extension.

5. **File Size Decoding**
   - Extract the original secret file size.
   - Determine the exact amount of data to retrieve.

6. **Secret Data Decoding**
   - Extract the least significant bits from the image bytes.
   - Reconstruct the original characters using bitwise operations.
   - Write the extracted information into the output file.

The final output is the recovered secret text file.

## 🛠️ Technologies Used

- C Programming
- File Handling
- Pointers
- Bitwise Operations
- Command-Line Arguments
- Structures
- Functions
- Makefiles
- BMP File Format

## 📂 Project Structure

- `main.c` – Main function and operation selection.
- `encode.c` – Encoding implementation.
- `decode.c` – Decoding implementation.
- `common.h` – Common declarations and definitions.
- `types.h` – Data types and status definitions.
- `Makefile` – Compilation and build instructions.

*Note: Adjust filenames according to your actual project structure.*

## 💻 Compilation

Compile the project using GCC:

```bash
gcc *.c -o steganography
```

Alternatively, use the Makefile if available:

```bash
make
```

## ▶️ Execution

Run the generated executable with the required command-line arguments for encoding or decoding.

```bash
./steganography
```

Refer to the command-line argument format implemented in the source code.

## 📚 Key Concepts Learned

- Understanding BMP image file structure and headers.
- Working with binary file operations.
- Implementing bitwise operations for data manipulation.
- Understanding LSB-based data hiding and extraction.
- Handling command-line arguments.
- Working with file pointers and file positioning.
- Managing file sizes and extensions.
- Debugging encoding and decoding operations.

## 🚧 Challenges Faced

- Understanding the BMP file header and pixel data organization.
- Embedding secret information without significantly changing the original image.
- Implementing bitwise operations to encode and decode individual bits.
- Maintaining correct file sizes and extension information.
- Handling insufficient image capacity and invalid input files.
- Ensuring accurate recovery of the original secret data.

## 👨‍💻 Author

**Hari Hara Ganesh A**

Electrical and Electronics Engineering Graduate

GitHub: https://github.com/hari-aspirant

