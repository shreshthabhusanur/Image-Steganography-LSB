#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

/* Structure to store decoding information */
typedef struct
{
    /* Stego image */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output file */
    char *output_fname;
    FILE *fptr_output;

    /* Secret file extension */
    int extn_size;
    char extn_secret_file[20];

    /* Secret file size */
    int size_secret_file;

} DecodeInfo;


/* Function declarations */

/* Read and validate command line arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Open input stego image */
Status open_decode_files(DecodeInfo *decInfo);

/* Skip BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode one byte from 8 image bytes */
Status decode_byte_from_lsb(char *image_buffer, char *data);

/* Decode integer from 32 image bytes */
Status decode_size_from_lsb(char *image_buffer, int *size);

/* Decode magic string */
Status decode_magic_string(const char *magic_string,
                           DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Create output file */
Status create_output_file(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Main decoding function */
Status do_decoding(DecodeInfo *decInfo);

#endif
