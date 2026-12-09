#include <stdio.h>
#include "decode.h"
//#include "types.h"
#include<string.h>
#include "common.h"

Status open_img_files(DecodeInfo *decInfo){
    decInfo->output_stego_img = fopen(decInfo->stego_name,"rb");
        if(decInfo->output_stego_img == NULL ){
            perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_name);

    	return failure;
    }
   
        return success;
    }
    Status do_decoding(char *argv[],DecodeInfo *decInfo){
    if(validate_decode_args(argv,decInfo)==failure){
        printf("Error : Validation failed\n");
        return failure;
    }
    else{
        printf("Validation Successful\n");
    }
    if(open_img_files(decInfo)==failure){
        printf("Error : Opening of the image file is failed\n");
        return failure;
    }
    else{
        printf("Opening of image file is successful\n");
    }
    if(skip_bmp_header(decInfo)==failure){
        printf("Error : Skipping the BMP header is failed\n");
        return failure;
    }
    else{
        printf("Skipped the BMP header ");

    }
    if(decode_magic_string(MAGIC_STRING,decInfo)==failure){
        printf("Error : Decoding of the magic string is failed\n");
        return failure;
    }
    else{
        printf("Decoding of the magic string is successful\n");
        
    }
    if(decode_secret_file_extn_size(decInfo)==failure){
        printf("Error : Decoding of the secret file extension size is failed\n");
        return failure;
    }
    else{
        printf(" Decoding of the secret file extension size is successful\n");
    }
    if(decode_secret_file_extn(decInfo)==failure){
        printf("Error : Decoding of the file extension is failed\n");
        return failure;
    }
    else{
        printf("Decoding of file extension is successful\n");
    }
    if(decode_secret_file_data(decInfo)==failure){
        printf("Error : Decoding of file data is failed\n");
        return failure;
    }
    else{
        printf("Decoding of file data is successful\n");
    }
    return success;

}
Status validate_decode_args(char *argv[],DecodeInfo *decInfo){
    int len = strlen(argv[2]);
    if(strcmp(argv[2]+len-4,".bmp")==0){
        printf("Storing the file name into the structure\n");
        strcpy(decInfo->stego_name,argv[2]);
    }
    else{
        printf("Error : .bmp is extension is only valid\n");
        return failure;
    }
    if(argv[3]==NULL){
       strcpy(decInfo->output_secret_fname,"Output");
        
    }
    else{
        strcpy(decInfo->output_secret_fname,argv[3]);
        char *extn = strrchr(decInfo->output_secret_fname,'.');
        if(extn != NULL){
            *extn = '\0';

        }
       
    }
    return success;
}

char decode_1byte_from_lsb(char *buffer_8){
  char ch=0;
   
    for(int i=7;i>=0;i--){
    char data = buffer_8[7-i] & 1;
    ch = (data << i ) | ch; 
    }
    return ch;
}

int decode_4byte_from_lsb( char *buffer_32){
    int ch = 0;
    for(int i=31;i>=0;i--){
       int data = buffer_32[31-i] & 1;
        ch = (data << i) | ch;
    }
    return ch;

}
Status skip_bmp_header(DecodeInfo *decInfo){
    printf("Skipping the BMP header");
    fseek(decInfo->output_stego_img,54,SEEK_SET);
    return success;


}
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo){
    printf("Decoding the Magic string is started\n");
    char img_bytes[8];
    char magic[strlen(magic_string)+1] ;
    int i;

    for( i=0;i<strlen(magic_string);i++){
    fread(img_bytes,8,1,decInfo->output_stego_img);
    magic[i] =decode_1byte_from_lsb(img_bytes);


}
magic[i] = '\0';
if(strcmp(magic_string,magic)==0){
    printf("Extracted Successfully\n");
    return success;
}
else{
    printf("Password Mismatched\n");
    return failure;
}
return success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo){
    printf("Started with Decoding the file extension size\n");
    char img_bytes[32];
    
    fread(img_bytes,32,1,decInfo->output_stego_img);
    decInfo->extn = decode_4byte_from_lsb(img_bytes);
   
        //printf("Decoding the File extension size is failed\n");
       // return failure;
    printf("Decoding file extension is %d\n",decInfo->extn);
    printf("Decoding the File extension size is Success\n");
    return success;
  

}
Status decode_secret_file_extn(DecodeInfo *decInfo){
   printf("Started with Decoding the file extension size\n");

char buffer[8];
int extn_size = decInfo->extn;
char extn[extn_size+1];
int pos = ftell(decInfo->output_stego_img);
printf("The position is at %d\n",pos);

int i;
for(i=0;i<extn_size;i++){
    fread(buffer,8,1,decInfo->output_stego_img);
    extn[i] = decode_1byte_from_lsb(buffer);
}
extn[extn_size] = '\0';
strcat(decInfo->output_secret_fname, extn);
//strcpy(decInfo->output_secret_fname,strcat(decInfo->output_secret_fname,extn));
decInfo->secret_fname = fopen(decInfo->output_secret_fname,"wb");
 printf("Now the position is at %ld\n",ftell(decInfo->output_stego_img));
printf("Decoding the file extension size is successful\n");
return success;

}
Status decode_secret_file_data(DecodeInfo *decInfo){
  printf("Started Decoding the secret file data\n");
    char img_bytes[32];
    fread(img_bytes,32,1,decInfo->output_stego_img);
    int secret_file_size = decode_4byte_from_lsb(img_bytes);
    printf("secret file size is %d\n",secret_file_size);
   // if(secret_file_size == failure){
     //   printf("Decoding the seceret file data is failed\n");
      //  return failure;
   // }
   // else{
        printf("Decoding the secret file data is successful\n");
        
   // }
     char buffer[8];
     printf("Secret file size: %d\n", secret_file_size);
    printf("Output file pointer: %p\n", (void *)decInfo->secret_fname);
    int pos = ftell(decInfo->output_stego_img);
    printf("The position is at %d\n",pos);

    
     for(int i=0;i<secret_file_size;i++){
        fread(buffer,8,1,decInfo->output_stego_img);
        char ch = decode_1byte_from_lsb(buffer);
        fwrite(&ch,1,1,decInfo->secret_fname);
     }

     printf("Now the position is at %ld\n",ftell(decInfo->output_stego_img));
     printf("\n----------------Decoding is done Successfully------------------\n");
     return success;

}