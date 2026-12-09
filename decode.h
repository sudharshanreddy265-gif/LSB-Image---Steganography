#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"
#include "common.h"

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Secret File Info */
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[5];
    long size_secret_file;
    char secret_data[100];

} DecodeInfo;

/* Decoding function prototypes */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_magic_string(const char *magic_string, FILE *fptr_stego_image);
Status decode_secret_file_extn_size(FILE *fptr_stego_image);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_size(FILE *fptr_stego_image);
Status decode_secret_file_data(DecodeInfo *decInfo);
Status decode_byte_from_lsb(char *data, char *image_buffer);
Status decode_size_from_lsb(long *size, char *image_buffer);

#endif