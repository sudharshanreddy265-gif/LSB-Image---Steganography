#include<stdio.h>
#include<string.h>
#include"decode.h"
#include"types.h"
#include"common.h"

Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo){
    char *p = strstr(argv[2],".bmp");
    if(p!=NULL && strcmp(p,".bmp")==0){
        decInfo->stego_image_fname = argv[2];
    }else{
        printf("Error: stego image must have the .bmp extension\n");
        return e_failure;
    }

    if(argv[3] != NULL){
        decInfo->secret_fname = argv[3];
    }else{
        decInfo->secret_fname = "decoded_secret";
        printf("MSG: Output filename not given, default base name taken as 'decoded_secret'.\n");

    }
    return e_success;
}
Status open_decode_files(DecodeInfo *decInfo){
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"r");
    if(decInfo->fptr_stego_image==NULL){
        printf("Error: unable to open file\n");
        return e_failure;
    }
    return e_success;
}
//helper function to decode 1byte from 8bytes
Status decode_byte_from_lsb(char *data,char *image_buffer){
    char ch = 0;
    for(int i=0;i<8;i++){
        char bit = image_buffer[i] & 1;
        ch = (ch<<1) | bit;
    }
    *data = ch;
    return e_success;
}
Status decode_size_from_lsb(long *size,char *image_buffer){
    long len = 0;
    for(int i=0;i<32;i++){
        char bit = image_buffer[i] & 1;
        len = (len<<1) | bit;
    }
    *size = len;
    return e_success;
}
//decoding magic string and comparing whether given image has hidden data or not
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo){
    //skipping first 54 bytes bcz it has nothing to check
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);
    int len = strlen(magic_string);
    char decoded_magic[len+1];
    for(int i=0;i<len;i++){
        char buffer[8];
        fread(buffer,1,8,decInfo->fptr_stego_image);
        decode_byte_from_lsb(&decoded_magic[i],buffer);

    }
    decoded_magic[len] = '\0';
    if(strcmp(decoded_magic,magic_string)==0){
        return e_success;
    }
    return e_failure;
}
//decoding secret file extension size
Status decode_secret_file_extn_size(long *extn_size,DecodeInfo *decInfo){
    char buffer[32];
    fread(buffer,1,32,decInfo->fptr_stego_image);
    decode_size_from_lsb(extn_size,buffer);
    return e_success;
}
//decoding secret file extension
Status decode_secret_file_extn(long extn_size,DecodeInfo *decInfo){
    for(int i=0;i<extn_size;i++){
        char buffer[8];
        fread(buffer,1,8,decInfo->fptr_stego_image);
        decode_byte_from_lsb(&decInfo->extn_secret_file[i],buffer);
    }
    decInfo->extn_secret_file[extn_size] = '\0';
    if(strstr(decInfo->secret_fname,decInfo->extn_secret_file)==NULL){
        strcat(decInfo->secret_fname,decInfo->extn_secret_file);
    }
    decInfo->fptr_secret = fopen(decInfo->secret_fname,"w");
    if(decInfo->fptr_secret==NULL){
        printf("Error: unable to open output file\n");
        return e_failure;
    }
    return e_success;
}
//decoding secret file size
Status decode_secret_file_size(long *file_size,DecodeInfo *decInfo){
    char buffer[32];
    fread(buffer,1,32,decInfo->fptr_stego_image);
    decode_size_from_lsb(file_size,buffer);
    decInfo->size_secret_file = *file_size;
    return e_success;
}
//decoding secret data
Status decode_secret_file_data(DecodeInfo*decInfo){
    char ch;
    for(int i=0;i<decInfo->size_secret_file;i++){
        char buffer[8];
        fread(buffer,1,8,decInfo->fptr_stego_image);
        decode_byte_from_lsb(&ch,buffer);
        fwrite(&ch,1,1,decInfo->fptr_secret);
    }
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo){
    printf("Opening required files\n");
    if(open_decode_files(decInfo)==e_failure){
        printf("Error:Failed to open Files\n");
        return e_failure;
    }

    printf("Decoding magic string\n");
    if(decode_magic_string(MAGIC_STRING,decInfo)==e_failure){
        printf("Error:Magic string mismatched or\ its not a stego file\n");
        return e_failure;
    }
    printf("Magic string is verified succesfully\n");

    long extn_size = 0;
    printf("decoding secret file extension size\n");
    if(decode_secret_file_extn_size(&extn_size,decInfo)==e_failure){
        printf("Error:Failed to decode extension size\n");
        return e_failure;
    }
    printf("Decoding secret file eztension\n");
    if(decode_secret_file_extn(extn_size,decInfo)==e_failure){
        printf("Error:Failed to decode extension of secret file\n");
        return e_failure;
    }
    printf("Output file is created: %s\n",decInfo->secret_fname);

    long file_size = 0;
    printf("Decoding secret file size\n");
    if(decode_secret_file_size(&file_size,decInfo)==e_failure){
        printf("Error:Failed to decode secret file size\n");
        return e_failure;
    }
    printf("Decoding secret file data\n");
    if(decode_secret_file_data(decInfo)==e_failure){
        printf("Error:Failed to decode secret data\n");
        return e_failure;
    }

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_secret);

    return e_success;
}