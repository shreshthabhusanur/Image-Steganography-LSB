#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "decode.h"
#include "types.h"
#include "common.h"


/*----------------------------------------------------------*/
/* Read and validate decode arguments                       */
/*----------------------------------------------------------*/

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    int len;

    /* Check stego image */
    if (argv[2] == NULL)
    {
        return e_failure;
    }

    len = strlen(argv[2]);

    if (len >= 4 && strcmp(argv[2] + len - 4, ".bmp") == 0)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    /* Output file name is optional */
    if (argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "decoded";
    }

    return e_success;
}


/*----------------------------------------------------------*/
/* Open files                                                */
/*----------------------------------------------------------*/

Status open_decode_files(DecodeInfo *decInfo)
{
    /* Open stego image */
    decInfo->fptr_stego_image =
        fopen(decInfo->stego_image_fname, "r");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr,
                "ERROR: Unable to open file %s\n",
                decInfo->stego_image_fname);

        return e_failure;
    }

    /*
     * Output file will be opened after extracting
     * the secret file extension.
     */

    return e_success;
}


/*----------------------------------------------------------*/
/* Skip BMP header                                           */
/*----------------------------------------------------------*/

Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image, 54, SEEK_SET);

    return e_success;
}


/*----------------------------------------------------------*/
/* Decode one byte from 8 image bytes                        */
/*----------------------------------------------------------*/

Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    int i;
    char ch = 0;

    for (i = 0; i < 8; i++)
    {
        ch = ch << 1;

        if (image_buffer[i] & 1)
        {
            ch = ch | 1;
        }
    }

    *data = ch;

    return e_success;
}


/*----------------------------------------------------------*/
/* Decode 32-bit integer from 32 image bytes                 */
/*----------------------------------------------------------*/

Status decode_size_from_lsb(char *image_buffer, int *size)
{
    int i;
    int value = 0;

    for (i = 0; i < 32; i++)
    {
        value = value << 1;

        if (image_buffer[i] & 1)
        {
            value = value | 1;
        }
    }

    *size = value;

    return e_success;
}


/*----------------------------------------------------------*/
/* Decode magic string                                       */
/*----------------------------------------------------------*/

Status decode_magic_string(const char *magic_string,
                           DecodeInfo *decInfo)
{
    int i;
    char image_buffer[8];
    char decoded_char;

    for (i = 0; magic_string[i] != '\0'; i++)
    {
        fread(image_buffer, 1, 8,
              decInfo->fptr_stego_image);

        decode_byte_from_lsb(image_buffer,
                             &decoded_char);

        if (decoded_char != magic_string[i])
        {
            return e_failure;
        }
    }

    return e_success;
}


/*----------------------------------------------------------*/
/* Decode secret file extension size                         */
/*----------------------------------------------------------*/

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[32];

    fread(image_buffer, 1, 32,
          decInfo->fptr_stego_image);

    if (decode_size_from_lsb(image_buffer,
                             &decInfo->extn_size) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}


/*----------------------------------------------------------*/
/* Decode secret file extension                             */
/*----------------------------------------------------------*/

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    int i;
    char image_buffer[8];
    char decoded_char;

    for (i = 0; i < decInfo->extn_size; i++)
    {
        fread(image_buffer, 1, 8,
              decInfo->fptr_stego_image);

        decode_byte_from_lsb(image_buffer,
                             &decoded_char);

        decInfo->extn_secret_file[i] = decoded_char;
    }

    decInfo->extn_secret_file[decInfo->extn_size] = '\0';

    return e_success;
}


/*----------------------------------------------------------*/
/* Decode secret file size                                  */
/*----------------------------------------------------------*/

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];

    fread(image_buffer, 1, 32,
          decInfo->fptr_stego_image);

    if (decode_size_from_lsb(image_buffer,
                             &decInfo->size_secret_file) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}


/*----------------------------------------------------------*/
/* Create output file                                        */
/*----------------------------------------------------------*/

Status create_output_file(DecodeInfo *decInfo)
{
    char filename[100];

    /*
     * If user supplied output filename,
     * use it directly.
     */
    if (decInfo->output_fname != NULL)
    {
        strcpy(filename, decInfo->output_fname);

        /*
         * Add extension extracted from image.
         */
        strcat(filename, decInfo->extn_secret_file);
    }

    decInfo->fptr_output = fopen(filename, "w");

    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    return e_success;
}


/*----------------------------------------------------------*/
/* Decode secret file data                                  */
/*----------------------------------------------------------*/

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    int i;
    char image_buffer[8];
    char decoded_char;

    for (i = 0; i < decInfo->size_secret_file; i++)
    {
        fread(image_buffer, 1, 8,
              decInfo->fptr_stego_image);

        decode_byte_from_lsb(image_buffer,
                             &decoded_char);

        fputc(decoded_char,
              decInfo->fptr_output);
    }

    return e_success;
}


/*----------------------------------------------------------*/
/* Main decoding function                                   */
/*----------------------------------------------------------*/

Status do_decoding(DecodeInfo *decInfo)
{
    /* Step 1: Open stego image */
    if (open_decode_files(decInfo) == e_failure)
    {
        printf("ERROR: Unable to open stego image\n");
        return e_failure;
    }

    /* Step 2: Skip BMP header */
    if (skip_bmp_header(decInfo->fptr_stego_image)
        == e_failure)
    {
        return e_failure;
    }

    /* Step 3: Decode magic string */
    if (decode_magic_string(MAGIC_STRING, decInfo)
        == e_failure)
    {
        printf("ERROR: Magic string mismatch\n");
        return e_failure;
    }

    /* Step 4: Decode extension size */
    if (decode_secret_file_extn_size(decInfo)
        == e_failure)
    {
        return e_failure;
    }

    /* Step 5: Decode extension */
    if (decode_secret_file_extn(decInfo)
        == e_failure)
    {
        return e_failure;
    }

    /* Step 6: Decode secret file size */
    if (decode_secret_file_size(decInfo)
        == e_failure)
    {
        return e_failure;
    }

    /* Step 7: Create output file */
    if (create_output_file(decInfo)
        == e_failure)
    {
        return e_failure;
    }

    /* Step 8: Decode secret data */
    if (decode_secret_file_data(decInfo)
        == e_failure)
    {
        return e_failure;
    }

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    return e_success;
}
