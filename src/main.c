#include <stdio.h>
#include <string.h>

#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    /* Check minimum arguments */
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("Encoding: ./a.out -e <source.bmp> <secret_file> <output.bmp>\n");
        printf("Decoding: ./a.out -d <stego.bmp> [output_file]\n");
        return 1;
    }

    /* Check operation type */
    if (check_operation_type(argv[1]) == e_encode)
    {
        /* Encoding */
        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("ERROR: Invalid arguments\n");
            return 1;
        }

        printf("INFO: Valid encoding arguments\n");

        if (do_encoding(&encInfo) == e_success)
        {
            printf("INFO: Encoding completed successfully\n");
        }
        else
        {
            printf("ERROR: Encoding failed\n");
            return 1;
        }
    }
    else if (check_operation_type(argv[1]) == e_decode)
    {
        /* Decoding */
        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("ERROR: Invalid arguments\n");
            return 1;
        }

        printf("INFO: Valid decoding arguments\n");

        if (do_decoding(&decInfo) == e_success)
        {
            printf("INFO: Decoding completed successfully\n");
        }
        else
        {
            printf("ERROR: Decoding failed\n");
            return 1;
        }
    }
    else
    {
        printf("ERROR: Unsupported operation\n");
        printf("Use -e for encoding or -d for decoding\n");
        return 1;
    }

    return 0;
}


/* Check whether operation is encoding or decoding */
OperationType check_operation_type(char *symbol)
{
    if (strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
