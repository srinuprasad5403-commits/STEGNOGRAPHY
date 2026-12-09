#ifndef DECODE_H
#define DECODE_H
#include "common.h"

typedef struct DecodeInfo{
    char stego_name[30];
    FILE *output_stego_img;
   
    int extn;

    char output_secret_fname[30];
    FILE *secret_fname;

}DecodeInfo;

/* Read and validate Decode args from argv */
Status validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(char *argv[], DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_img_files(DecodeInfo *decInfo);

/*Skip the BMP Header*/
Status skip_bmp_header(DecodeInfo *decInfo);

/* Decode magic string */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extenstion size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode 1 byte from LSB of image data array */
char decode_1byte_from_lsb(char *buffer_8);

/* Decode 4byte(int) from LSB of image data array */
int  decode_4byte_from_lsb( char *buffer_32);


#endif