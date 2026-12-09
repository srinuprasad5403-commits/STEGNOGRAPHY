#include <stdio.h>
#include "encode.h"
//#include "types.h"
#include<string.h>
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

    // Return image capacity
    rewind(fptr_image);
    return width * height * 3;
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
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "r");

    if (encInfo->src_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return failure;
    }

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "r");

    if (encInfo->secret_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return failure;
    }

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "w");

    if (encInfo->output_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->output_image_fname);

    	return failure;
    }

    return success;
}
Opr_type check_operation(char *option){
    if (strcmp(option,"-e")==0){
        return encode;
    }
    else if (strcmp(option,"-d")==0){
        return decode;
    }
    else return unsupported;

}
Status do_encoding(char *argv[], EncodeInfo *encInfo){
    //rewind(encInfo->src_image_fptr);
     if(validate_encode_args(argv, encInfo)==failure){
        printf("Error : Validation Failed \n");
        return failure;
     }
     else{
        printf("Validation is successful...\n");
       // return success;
     }
        if(open_files(encInfo)==failure){
            printf("Error : Opening of files is failed..\n");
        return failure;
        }
        else{
            printf("Opening of files is successful..\n");
         //   return success;
        }
    if(check_capacity(encInfo)==failure){
        printf("Error : Capacity is checking is failed..\n");
        return failure;
    }
    else{
        printf("Check capacity is successful..\n");
       // return success;
    }
    if(copy_bmp_header(encInfo)==failure){
        printf("Error : Copy of BMP header is failed..\n");
        return failure;
    }
    else{
        printf("Copying of BMP Header is Done\n");
       // return success;
    }
    if(encode_magic_string(MAGIC_STRING,encInfo)==failure){
       printf("Error : Encoding of Magic String is failed..\n");
        return failure;
    }
    else{
        printf("Encoding of Magic String is Successful..\n");
      //  return success;
    }
    if(encode_secret_file_extn_size(encInfo)==failure){
        printf("Error : Encoding of Secret file extension is failed..\n");
        return failure;
    }
    else{
         printf("Encoding of Secret file extension is Success..\n");
       //  return success;
    }
    if(encode_secret_file_extn(encInfo)==failure){
         printf("Error : Encoding of Secret file extension is failed..\n");
        return failure;
    }
    else{
         printf("Encoding of Secret file extension is Success..\n");
        // return success;
    }
    if(encode_secret_file_data(encInfo)==failure){
         printf("Error : Encoding of Secret file data is failed..\n");
        return failure;
    }
    else{
      printf("Encoding of Secret file data is Success..\n");
     // return success;
    }
    if(copy_remaining_img_data(encInfo) == failure){
        printf("Error : Copy of remainning data is failed.\n");
        return failure;
    }
    else{
        printf("Copy of remainning data is Success.\n");
      //  return success;
    }
    return success;
}

Status validate_encode_args(char *argv[], EncodeInfo *encInfo){
    int len = strlen(argv[2]);
    if(strcmp(argv[2]+len-4,".bmp")==0){
        encInfo->src_image_fname = argv[2];
    }
    else{
        printf("Error : the source image extension should be with .bmp\n");
        return failure;
    }
    char *extn = strrchr(argv[3],'.');
    if(extn != NULL && 
        (strcmp(extn,".txt")==0 ||
        strcmp(extn,".c")==0 || strcmp(extn,".cpp")==0 || 
        strcmp(extn,".py")==0 || strcmp(extn,".sh")==0)){
        encInfo->secret_fname = argv[3];
       strcpy(encInfo->secret_extn,extn);
       encInfo->secret_extn_size=strlen(extn);
    }
    else{
        printf("Error : The extension is not supported\n");
        return failure;
    }
  
    if(argv[4] == NULL){
        encInfo->output_image_fname = "stego.bmp";
       
    }
    else {
        int len1 = strlen(argv[4]);
        if(len1>=4 && strcmp(argv[4] + len1 - 4,".bmp")==0 ){
            encInfo->output_image_fname = argv[4];
        }
        else {
            printf("Error : The extension is not supported \n");
            return failure;
        }

    }
     return success;


}

unsigned int get_file_size(FILE *fptr){
    fseek(fptr,0,SEEK_END);
    unsigned int  size = ftell(fptr);
    rewind(fptr);
    return size;
}
Status check_capacity(EncodeInfo *encInfo){
    unsigned img_capacity = get_image_size_for_bmp(encInfo->src_image_fptr);
    encInfo->secret_file_size = get_file_size(encInfo->secret_fptr);

    unsigned required_capacity = ((strlen(MAGIC_STRING)) + (sizeof(int))+ (strlen(encInfo->secret_extn)) + (sizeof(int)) + (encInfo->secret_file_size)) * 8;
    if (img_capacity < required_capacity){
        printf("Error : The image size should be greater than secret file\n");
        return failure;
    }
    else{
        printf("The capacity is enough to store the content.\n");
   
}
 return success;

}
Status copy_bmp_header(EncodeInfo *encInfo){
    char buffer[54];
   
    fread(buffer,54,1,encInfo->src_image_fptr);
       // printf("Error : Read operation is Failed\n");
        //return failure;
    
    
     fwrite(buffer,54,1,encInfo->output_image_fptr);
       // printf("Error : write operation is Failed\n");
        //return failure;
    
   
    printf("Copied the BMP header successfully\n");
    return success;
}

Status encode_1byte_to_lsb(char data, char *buffer_8){
    //printf("Encoding of 1 byte is started\n");
   
    int get_msb;
    for(int i=7;i>=0;i--){
        get_msb = (data >> i) & 1;
        //get_msb = get_msb >> i;
         buffer_8[7-i] =  buffer_8[7-i] & ~(1);
         buffer_8[7-i] = buffer_8[7-i] | get_msb;
    }
  //  printf("Encoding of 1 byte is done successfully..\n");
    return success;

}
Status encode_4byte_to_lsb(int data, char *buffer_32){
  //  printf("Encoding of 4 bytes is started");
    int get_msb;
    for(int i=31;i>=0;i--){
        get_msb = (data >> i) & 1;
        buffer_32[31-i] = buffer_32[31-i] & ~(1);
        buffer_32[31-i] = buffer_32[31-i] | get_msb;
    }
  //  printf("Encoding of 4 bytes is done successfully..\n");
    return success;
}
Status encode_magic_string( char *magic_string, EncodeInfo *encInfo){
    printf("Encoding of Magic String is started..\n");
    char img_bytes[8];
    for(int i=0;i<strlen(MAGIC_STRING);i++){
        fread(img_bytes,8,1,encInfo->src_image_fptr);
        encode_1byte_to_lsb(magic_string[i],img_bytes);
        fwrite(img_bytes,8,1,encInfo->output_image_fptr);
    }
    printf("Encoding of Magic String is done successfully..\n");
    return success;
}
Status encode_secret_file_extn_size(EncodeInfo *encInfo){
     printf("Started with encode_secret-file data...\n");

    char img_bytes[32];
    if(fread(img_bytes,32,1,encInfo->src_image_fptr)==0){
        return failure;
    }
    encode_4byte_to_lsb(encInfo->secret_extn_size,img_bytes);
    if(fwrite(img_bytes,32,1,encInfo->output_image_fptr)==0){
        return failure;
    }
     printf("Encoding of the secret file extension is done Successfully.\n");
    return success;
}
Status encode_secret_file_extn(EncodeInfo *encInfo){
    printf("Started with encode_secret-file data...\n");
    char buffer[8];
    for(int i=0;i<strlen(encInfo->secret_extn);i++){
       if( fread(buffer,8,1,encInfo->src_image_fptr)==0){
        return failure;
       }
        encode_1byte_to_lsb(encInfo->secret_extn[i],buffer);
       if( fwrite(buffer,8,1,encInfo->output_image_fptr)==0){
        return failure;

       }

    }
    printf("Encoding of the secret file extension is done Successfully.\n");
    return success;
}
Status encode_secret_file_data(EncodeInfo *encInfo){
    printf("Started with encode_secret-file data...\n");
     char img_bytes[32];
    fread(img_bytes,32,1,encInfo->src_image_fptr);
    encode_4byte_to_lsb(encInfo->secret_file_size,img_bytes);
    fwrite(img_bytes,32,1,encInfo->output_image_fptr);
    printf("Completed Successfully.\n");

    char buffer[8];
    char secret_byte;

    for(int i=0;i<encInfo->secret_file_size;i++){
       fread(&secret_byte, 1, 1, encInfo->secret_fptr);
        fread(buffer,8,1,encInfo->src_image_fptr);
        encode_1byte_to_lsb(secret_byte,buffer);
        fwrite(buffer,8,1,encInfo->output_image_fptr);
    }
    printf("Completed Successfully.\n");
   
    return success;
}
Status copy_remaining_img_data(EncodeInfo * encInfo){
    printf("Started copying the remaining data...\n");
int ch;
printf("%ld\n",ftell(encInfo->src_image_fptr));
printf("%ld\n",ftell(encInfo->output_image_fptr));
while((ch=fgetc(encInfo->src_image_fptr)) != EOF){
    fputc(ch,encInfo->output_image_fptr);
}

// while(fread(&ch, 1, 1, encInfo->src_image_fptr) != 0)
// {
//     fwrite(&ch, 1, 1, encInfo->output_image_fptr);
// }
printf("\n-----------------------Encoding is done Successfully-----------------------\n");
return success;

}