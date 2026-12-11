#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    //printf("enterd get image size");
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    uint size;
    fseek(fptr,0,SEEK_END);
    size=ftell(fptr);
    rewind(fptr);
    printf("file name got successfully\n");

    return size;

}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
     int len;

    // Check minimum number of arguments
    if (argv[2] == NULL || argv[3] == NULL)
    {
        return e_failure;
    }

    // Source image file (.bmp)
    len = strlen(argv[2]);
    if (len >= 4 && strcmp(argv[2] + len - 4, ".bmp") == 0)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    // Secret file
    if (strchr(argv[3], '.') != NULL)
    {
        encInfo->sec_fname = argv[3];
    }
    else
    {
        return e_failure;
    }

    // Output image file (.bmp) - optional
    if (argv[4] != NULL)
    {
        len = strlen(argv[4]);

        if (len >= 4 && strcmp(argv[4] + len - 4, ".bmp") == 0)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    printf("read and validated successfully\n");

    return e_success;
}

    

    // step 1 -> check argv[2] having .bmp
        // yes -> encInfo -> src_image_fname = argv[2], goto next step;
        // no -> return e_failure;

    // step 2 -> check argv[3] is having extn or not
        // yes -> encInfo -> sec_fname = argv[3]; , extn_secret_file and store secret file extn
        // no -> return e_failure
    
    // step 3 -> check argv[4] != NULL or not
        // yes -> check argv[4] having .bmp
                // yes -> encInfo -> stego_image_fname = argv[4];
                // no -> return e_failure;
        // no -> encInfo -> stego_image_fname = "stego.bmp"

    // return e_success;


Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    //printf("enterd open files");
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->sec_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->sec_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success

    printf("file opened successfully\n");
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    // step 1 -> encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);
    
    // step 2 -> encInfo -> size_secret_file = call get_file_size(encInfo -> fptr_secret);

    //step 3 -> check encInfo -> image_capacity > 16 + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8)
        // yes -> return e_success;
        // no -> return e_failure;

    //printf("inside check capacity");
    uint image_capacity;

    /* Get source image capacity */
    image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    /* Get secret file size */
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    /* Required capacity:54 bytes BMP header +Magic string +Extension size +Extension +Secret file size +Secret data
    */
    if (image_capacity >= (54 +(strlen(MAGIC_STRING) * 8) +(sizeof(int) * 8) +(strlen(encInfo->extn_secret_file) * 8) +(sizeof(int) * 8) +(encInfo->size_secret_file * 8)))
    {
        printf("capacity check is successful\n");
        return e_success;
    }

    return e_failure;


    
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    // char buffer[54];
    // step 1 -> rewing fptr_src_image to 0th pos
    // step 2 -> read 54 bytes from src file pointer
    // step 3 -> write 45 bytes to dest file
    // return e_success;

    
    
    char header[54];

    rewind(fptr_src_image);
    rewind(fptr_dest_image);

    fread(header, 1, 54, fptr_src_image);
    fwrite(header, 1, 54, fptr_dest_image);

    printf("bmp header copied successfully\n");

    return e_success;

    


}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    // char buffer[8];

    // step 1 -> read 8 bytes from src file
    // step 2 -> encode_byte_to_lsb(magic_string[i], buffer);
    // step 3 -> write 8 bytes to dest file
    // repeat this strlen(magic_string) from step 1

    
    
    int i;
    char image_buffer[8];

    for (i = 0; magic_string[i] != '\0'; i++)
    {
        fread(image_buffer, 8, 1, encInfo->fptr_src_image);

        encode_byte_to_lsb(magic_string[i], image_buffer);

        fwrite(image_buffer, 8, 1, encInfo->fptr_stego_image);
    }

    printf("magic string encoded successfully\n");

    return e_success;

    
    

   


}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    // char buffer[32];
    // step 1 -> read 32 bytes from src file
    // step 2 -> encode_size_to_lsb(size, buffer);
    // step 3 -> write 8 bytes to dest file

    
    char image_buffer[32];

    fread(image_buffer, 32, 1, encInfo->fptr_src_image);

    encode_size_to_lsb(size, image_buffer);

    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);

    printf("secrete file extension size encoded successfully\n");

    return e_success;

}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    // char buffer[8];

    // step 1 -> read 8 bytes from src file
    // step 2 -> encode_byte_to_lsb(file_extn[i], buffer);
    // step 3 -> write 8 bytes to dest file
    // repeat this strlen(file_extn) from step 1

    
    int i;
    char image_buffer[8];

    for (i = 0; file_extn[i] != '\0'; i++)
    {
        fread(image_buffer, 8, 1, encInfo->fptr_src_image);

        encode_byte_to_lsb(file_extn[i], image_buffer);

        fwrite(image_buffer, 8, 1, encInfo->fptr_stego_image);
    }

    printf("secrete file extension encoded successfully\n");

    return e_success;

}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
   // char buffer[32];
    // step 1 -> read 32 bytes from src file
    // step 2 -> encode_size_to_lsb(file_size, buffer);
    // step 3 -> write 8 bytes to dest file

    
    char image_buffer[32];

    fread(image_buffer, 32, 1, encInfo->fptr_src_image);

    encode_size_to_lsb(file_size, image_buffer);

    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);

    printf("secrete file size encoded successfully\n");

    return e_success;

}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    //store secret data from file to member

    // char buffer[8];

    // step 1 -> read 8 bytes from src file
    // step 2 -> encode_byte_to_lsb(encInfo -> secret_data[i], buffer);
    // step 3 -> write 8 bytes to dest file
    // repeat this encInfo -> size_secret_file from step 1

    
    char secret_data;
    char image_buffer[8];

    while (fread(&secret_data, 1, 1, encInfo->fptr_secret) == 1)
    {
        fread(image_buffer, 8, 1, encInfo->fptr_src_image);

        encode_byte_to_lsb(secret_data, image_buffer);

        fwrite(image_buffer, 8, 1, encInfo->fptr_stego_image);
    }

    printf("secrete file data encoded successfully\n");

    return e_success;

}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    // write the logic to copy the data

    // return e_success


    int ch;

    while ((ch = fgetc(fptr_src)) != EOF)
    {
        fputc(ch, fptr_dest);
    }


    printf("remaining data copied successfully\n");

    return e_success;

}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
   //    write logic to encode data in lsb

   
    int i;

    for (i = 0; i < 8; i++)
    {
        if ((data >> (7 - i)) & 1)
        {
            image_buffer[i] = image_buffer[i] | 1;   // Set LSB to 1
        }
        else
        {
            if (image_buffer[i] % 2 != 0)
            {
                image_buffer[i]--;   // Make LSB 0
            }
        }
    }

    return e_success;

}

Status encode_size_to_lsb(int size, char *image_buffer)
{
   //    write logic to encode data in lsb

   
    int i;

    for (i = 31; i >= 0; i--)
    {
        if ((size >> i) & 1)
        {
            image_buffer[31 - i] |= 1;      // Set LSB to 1
        }
        else
        {
            image_buffer[31 - i] &= ~1;     // Clear LSB to 0
        }
    }

    return e_success;

}

Status do_encoding(EncodeInfo *encInfo)
{
    // step 1 -> check open_files(encInfo) is returning e_success or not
        // no -> print error msg and return e_failure
        // yes -> print success msg and go to next step

    // step 2 -> check check_capacity(encInfo) is returning e_success or not
        // no -> print error msg and return e_failure
        // yes -> print success msg and go to next step

    // step 3 -> check copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) success or not
        // yes -> print success msg goto next step

    // step 4 -> call encode_magic_string(MAGIC_STRING, encInfo)

    // step 5 -> call encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo)

    // step 6 -> call encode_secret_file_extn(encInfo -> extn_secret_file, encInfo)

    // step 7 -> call encode_secret_file_size(encInfo -> size_secret_file, encInfo)

    // step 8 -> encode_secret_file_data(encInfo);

    // step 9 -> copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)
        // yes -> print success msg

    // return e_success

    //printf("inside do encoding");
    if (open_files(encInfo) == e_failure)
    {
        printf("ERROR: Unable to open files\n");
        return e_failure;
    }

    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: Insufficient image capacity\n");
        return e_failure;
    }

    if (copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_extn(encInfo->extn_secret_file,encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_size(encInfo->size_secret_file,encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_data(encInfo) == e_failure)
        return e_failure;

    if (copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    return e_success;



}
