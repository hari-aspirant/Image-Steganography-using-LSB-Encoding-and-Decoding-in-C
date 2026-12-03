#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "encode.h"
#include "common.h"

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);
    rewind(fptr_image);

    // Return image capacity
    return width * height * 3; // due to rgb (3) bytes,
}

unsigned int get_file_size(FILE *fptr)
{
    // counting the number of character present in the secret file 
    unsigned int count = 0;
    rewind(fptr);
    while (fgetc(fptr) != EOF)
    {
        count++;
    }
    rewind(fptr);
    return count;
}


/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: success or failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "rb"); //Opening the input bmp file

    if (encInfo->src_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR-> Unable to open file %s\n", encInfo->src_image_fname);

    	return failure;
    }
    else
    {
        printf("-----> The input .bmp file is opened <------\n");
    }
    

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "rb"); //Opening the secret file

    if (encInfo->secret_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return failure;
    }
    else
    {
        printf("-------> The secret file is opened <--------\n");

    }
    

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "wb"); // opening the output file(bmp)

    if (encInfo->output_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->output_image_fname);

    	return failure;
    }
    else
    {
        printf("-------> The output .bmp file is opened <-------\n");
    }
    printf("ALL FILES ARE OPENED SUCESSFULLY\n");

    return success;
}

Opr_type check_operation(char *option) // Operation check
{
    if(strcmp(option,"-e")==0)
    {
        return encode;   // Encoding process
    }
    else if(strcmp(option,"-d")==0)
    {
        return decode; // Decoding process
    }
    else
    {
        return unsupported; //Invalid
    }
}

Status validate_encode_args(char *argv[], EncodeInfo *encInfo) // validate the arguments
{
    // Check source image extension
    printf("VALIDATION FOR ENCODING ARGUMENTS STARTED...\n");
    char *extn = strrchr(argv[2], '.');
    if (extn == NULL || strcmp(extn, ".bmp") != 0)
    {
        printf("Error -> Source image must be a .bmp file\n");
        return failure;
    }
    encInfo->src_image_fname = argv[2];

    // Check secret file extension
    extn = strrchr(argv[3], '.');

    if (extn == NULL)
    {
        printf("Error -> Secret file has no extension\n");
        return failure;
    }

    if (strcmp(extn, ".txt") != 0 &&strcmp(extn, ".c") != 0 && strcmp(extn, ".sh")!= 0 &&
        strcmp(extn, ".py") != 0 && strcmp(extn, ".c++")!= 0 &&strcmp(extn, ".cpp")!= 0)
    {
        printf("Error -> Invalid secret file extension\n");
        return failure;
    }

    // Store secret filename and extension
    encInfo->secret_fname = argv[3];
    strcpy(encInfo->secret_extn, extn);
    encInfo->secret_extn_size = strlen(extn);   
    // Store output image filename
if (argv[4] != NULL)
{
    extn = strrchr(argv[4], '.');
    if (extn != NULL && strcmp(extn, ".bmp") == 0)
    {
        encInfo->output_image_fname = argv[4]; // copy the output bmp filename
    }
    else
    {
        printf("Error -> Invalid output image extension\n");
        return failure;
    }
}
else
{
    printf("THE USER DID'NT PASSED THE OUTPUT FILE NAME AS A ARGUMENT\n..SO ENCODER TOOK 'steg.bmp' A DEFAULT FILENAME\n");
    encInfo->output_image_fname = "steg.bmp"; // use a default name if the argv[4] is NULL
}
return success;
}

// Main encoding function to start the process
Status do_encoding(char *argv[], EncodeInfo *encInfo)
{
    printf("----------------------------------------------------\n");
    printf("         THE ENCODING PROCESS STARTED             \n");
    printf("----------------------------------------------------\n");
    if(validate_encode_args(argv, encInfo) == failure)
        return failure;

    if(open_files(encInfo) == failure)
        return failure;

    if(check_capacity(encInfo) == failure)
        return failure;

    if(copy_bmp_header(encInfo) == failure)
        return failure;

    if(encode_magic_string(MAGIC_STRING, encInfo) == failure)
        return failure;

    if(encode_secret_file_extn(encInfo) == failure)
        return failure;

    if(encode_secret_file_data(encInfo) == failure)
        return failure;

    if(copy_remaining_img_data(encInfo) == failure)
        return failure;

    fclose(encInfo->src_image_fptr);
    fclose(encInfo->secret_fptr);
    fclose(encInfo->output_image_fptr);
    printf("---------------------------------------------------------------\n");
    printf("         THE ENCODING PROCESS COMPLETED SUCESSFULLY             \n");
    printf("----------------------------------------------------------------\n");

    return success;
}

// Check the capacity of image to store the data
Status check_capacity(EncodeInfo *encInfo)
{
    printf("Checking cpacity to store the secret file in .bmp file......\n");
    unsigned int image_size;
    unsigned int encoding_size;
    encInfo->secret_file_size = get_file_size(encInfo->secret_fptr);
    image_size = get_image_size_for_bmp(encInfo->src_image_fptr);
    encoding_size = (strlen(MAGIC_STRING) + 4/*sizeof(secret_extension size = strlen(.txt))*/ + encInfo->secret_extn_size + 4 +
                 encInfo->secret_file_size) * 8;

    if (image_size >= encoding_size)
    {
        printf("Capacity is available to store the secret image\n");
        return success;
    }
    else
    {
        printf("Error--> Image does not have enough capacity\n");
        return failure;
    }
}

// The main concept of storing the one bit data to one byte image data(LSB)
Status encode_1byte_to_lsb(char data, char *buffer_8)
{
        for(int i=7;i>=0;i--)
        {
                int bit = data & (1 << i); // geting the i th  bit
                bit = bit >> i; // moving that bit to  LSB
                int mask = (1<<0); // mask of 1
                buffer_8[7-i] = buffer_8[7-i] & ~mask; // clearing the LSB buffer
                buffer_8[7-i] = buffer_8[7-i] | bit; // replacing the LSB bit
        }

        return success;
}

// Main encoding to store (int) data in to image bytes
Status encode_4byte_to_lsb(int data, char *buffer_32)
{
    for(int i=31;i>=0;i--)
        {
                int bit = data & (1 << i);
                bit = bit >> i;
                int mask = (1<<0);
                buffer_32[31-i] = buffer_32[31-i] & ~mask;
                buffer_32[31-i] = buffer_32[31-i] | bit;
        }
        return success;

}

// directly copying the image header file to output image file
Status copy_bmp_header(EncodeInfo *encInfo)
{
    printf("Copying .bmp header......\n");
    char buffer[54];
    fread(buffer, 54 , 1, encInfo->src_image_fptr);
    fwrite(buffer, 54 , 1 , encInfo->output_image_fptr);
    printf("copying success...\n");
    return success;
}

// Encoding the passkey (#*)
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("The encoding started for magic string '#*'......\n");
    char img_byte[8];
    for(int i=0;i<(strlen(magic_string));i++)
    {
        fread(img_byte, 8, 1, encInfo->src_image_fptr);
        encode_1byte_to_lsb(magic_string[i], img_byte);
        fwrite(img_byte, 8 , 1 , encInfo->output_image_fptr);

    }
    printf("Encoding magic string success\n");
    return success;
}

// Encoding the size of extension and the name of extension
Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    // size 
    printf("The encoding started for secret file extension size......\n");
    char img_byte[32];
    fread(img_byte, 32, 1, encInfo->src_image_fptr);
    encode_4byte_to_lsb(encInfo->secret_extn_size, img_byte);
    fwrite(img_byte, 32, 1, encInfo->output_image_fptr);
    printf("Encoding secret file extension size success\n");
    // file
    char img_byte8[8];
    printf("The encoding started for secret file extension......\n");
    for(int i=0;i<encInfo->secret_extn_size;i++)
    {
        fread(img_byte8, 8, 1, encInfo->src_image_fptr);
        encode_1byte_to_lsb(encInfo->secret_extn[i], img_byte8);
        fwrite(img_byte8, 8 , 1 , encInfo->output_image_fptr);
    }
     printf("Encoding secret file extension  success\n");
    return success;
}
// Encoding the secret file size and data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    //size
    printf("The encoding started for secret file data size......\n");
    char img_byte[32],ch;
    fread(img_byte, 32, 1, encInfo->src_image_fptr);
    encode_4byte_to_lsb(encInfo->secret_file_size, img_byte);
    fwrite(img_byte, 32, 1, encInfo->output_image_fptr);
    printf("Encoding secret file extension data size success\n");
    // file
    char img_byte8[8];
    printf("The encoding started for file data ......\n");
    for(int i=0;i<encInfo->secret_file_size;i++)
    {
        ch = fgetc(encInfo->secret_fptr);
        fread(img_byte8, 8, 1, encInfo->src_image_fptr);
        encode_1byte_to_lsb(ch, img_byte8);
        fwrite(img_byte8, 8 , 1 , encInfo->output_image_fptr);
    }
    printf("Encoding  file data successfully completed\n");
    return success;

}
// copying the remaining data after encoding
Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    printf("Copying the remaining image data...\n");
    int ch;
    while((ch = fgetc(encInfo->src_image_fptr)) != EOF)
    {
        fputc(ch, encInfo->output_image_fptr);
    }
    printf("Successfully copied the remaining data\n");
    return success;
}


