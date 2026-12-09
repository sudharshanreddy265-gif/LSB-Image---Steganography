#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include<string.h>

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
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
    // return secret file size
    fseek(fptr,0,SEEK_END);
    long size = ftell(fptr);
    rewind(fptr);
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
    // step 1 -> check argv[2] is having .bmp or not
        //yes -> store the file name into encInfo -> src_image_fname = argv[2]
        //no - > return e_failure
        char *p = strstr(argv[2],".bmp");
        if(p!=NULL){
            encInfo->src_image_fname = argv[2];
        }else{
            printf("Error: source image must have .bmp extension\n");
            return e_failure;
        }

    // step 2 -> check argv[3] is having extn there or not 
        // yes - > store the file name into encInfo -> secret_fname = argv[3]
        // no -> return e_failure
        char *p1 = strchr(argv[3],'.');
        if(p1!=NULL){
    
            encInfo->secret_fname = argv[3];
            strcpy(encInfo->extn_secret_file,p1);
        }else{
            printf("ERROR: Secret file has no extension.\n");
            return e_failure;
        }
    // step 3 -> check argv[4] is NULL or not
        //yes -> check argv[4] is having .bmp or not
                //yes -> store the file name into encInfo -> stego_image_fname = argv[4]
                //no - > return e_failure
        
        //no -> store default name the encInfo -> stego_image_fname = "stego.bmp"
        if(argv[4]!=NULL){
            char *p2 = strstr(argv[4],".bmp");
            if(p2!=NULL){
                encInfo->stego_image_fname = argv[4];
            }else{
                printf("ERROR: Output stego image must be a .bmp file.\n");
                return e_failure;
            }
        }else{
            encInfo->stego_image_fname = "stego.bmp";
            printf("MSG: output filename not given defaulty taken as 'stego.bmp'.\n");
        }
    return e_success;
    // return e_success;


}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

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
    return e_success;
}
//getting size
/*uint get_file_size(FILE *fptr){
        fseek(fptr,0,SEEK_END);
        long size = ftell(fptr);
        rewind(fptr);
        return size;
}*/

Status check_capacity(EncodeInfo *encInfo)
{
    // Magic                 = 2 × 8 = 16
    // Extension size        = 4 × 8 = 32
    // Extension             = 4 × 8 = 32
    // Secret size           = 4 × 8 = 32
    // Secret data           = 9 × 8 = 72

    //step 1 -> encInfo -> image_capacity = call get_image_size_for_bmp(encoInfo -> fptr_src_image)
    encInfo->image_capacity =get_image_size_for_bmp(encInfo -> fptr_src_image);
    //step 2 -> encInfo -> size_secret_file = call get_file_size(encInfo -> fptr_secret)
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    //step 3 -> check encInfo -> image_capacity > 16 + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8)
                //t -> return e_success;
                //f -> return e_failure
    long requiresize = 16+32+(strlen(encInfo->extn_secret_file)*8)+32+(encInfo->size_secret_file*8);
    if(encInfo->image_capacity>=requiresize){
        return e_success;
    }else{
        printf("size is not enough to store information\n");
        return e_failure;
    }
   
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    // step 1 -> rewind source file pointer
    // declare one character buffer of size 54
    // step 2 -> read 54 bytes from source file fread()
    // step 3 -> write 54 bytes to dest file fwrite()
    // return e_success
    rewind(fptr_src_image);
    char copy[54];
    int source = fread(copy,1,54,fptr_src_image);
    if(source!=54){
        return e_failure;
    }
    int dest = fwrite(copy,1,54,fptr_dest_image);
    if(dest!=54){
        return e_failure;
    }
    return e_success;
}
//helper function
Status encode_byte_to_lsb(char data,char *imgbuffer){
    for(int i=0;i<8;i++){
        imgbuffer[i] = imgbuffer[i]&~1;//clear lsb bit in 0indexbyte in buffer
        char bit = ((data>>(7-i))&1);
        imgbuffer[i] = imgbuffer[i] | bit;

    }
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    // char buffer[8];
    //step 1 -> read 8 bytes from source file
    //step 2 -> call encode_byte_to_lsb(magic_string[i], buffer)
    //step 3 -> write the buffer into dest file
    // repeat this for strlen(magic_string) times from step 1
    int size = strlen(magic_string);//2
    for(int i=0;i<size;i++){
        char imgbuffer[8];
        fread(imgbuffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i],imgbuffer);
        fwrite(imgbuffer,1,8,encInfo->fptr_stego_image);
    }
    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer,1,32,encInfo->fptr_src_image);
    /*for(int i=0;i<32;i++){
        buffer[i] = buffer[i]&~1;
        char bit = ((size>>(31-i))&1);
        buffer[i] = buffer[i] | bit;
    }*/
    encode_size_to_lsb(size, buffer);
    fwrite(buffer,1,32,encInfo->fptr_stego_image);
    return e_success;
    //step 1 -> read 32 bytes from source file

    //step 2 -> call encode_size_to_lsb(size, buffer)

    //step 3 -> write the buffer into dest file
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int size = strlen(file_extn);

    for(int i=0;i<size;i++){
        char buffer[8];
        fread(buffer,1,8,encInfo->fptr_src_image);
        //buffer[i] = buffer[i] & ~1;
        encode_byte_to_lsb(file_extn[i],buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);
    }
    return e_success;
    //step 1 -> read 8 bytes from source file

    //step 2 -> call encode_byte_to_lsb(file_extn[i], buffer)

    //step 3 -> write the buffer into dest file

    // repeat this for strlen(file_extn) times from step 1   
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer,1,32,encInfo->fptr_src_image);
    /*for(int i=0;i<32;i++){

        buffer[i] = buffer[i]&~1;
        char bit = ((file_size>>(31-i))&1);
        buffer[i] = buffer[i] | bit;

    }*/
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer,1,32,encInfo->fptr_stego_image);
    return e_success;
    //step 1 -> read 32 bytes from source file

    //step 2 -> call encode_size_to_lsb(file_size, buffer)

    //step 3 -> write the buffer into dest file
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    // Move pointer to beginning of secret file
    //step 1 -> read secret data from file and store it into encInfo -> secret_data
    // char buffer[8];
    //step 2 -> read 8 bytes from source file
    //step 3 -> call encode_byte_to_lsb(encInfo -> secret_data[i], buffer)
    //step 4 -> write the buffer into dest file
    // repeat this for size_secret_file times from step 2
    rewind(encInfo->fptr_secret);
    long int size = encInfo->size_secret_file;
    char ch;
    for(int i=0;i<size;i++){
        fread(&ch,1,1,encInfo->fptr_secret);
        char buffer[8];
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(ch,buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);

    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while(fread(&ch, 1, 1, fptr_src) == 1)   // Read remaining bytes
    {
        fwrite(&ch, 1, 1, fptr_dest);       // Write to destination
    }

    if(ftell(fptr_src) == ftell(fptr_dest))  // Check if both pointers match
    {
        return e_success;
    }
    return e_failure;
}

/*Status encode_byte_to_lsb(char data, char *image_buffer)
{
    // Repeat for 8 bits
    // Extract LSB from data
    // Clear LSB of image byte
    // Put data bit into image LSB
    // Shift data right
    for(int i=0;i<8;i++){

        image_buffer[i] = image_buffer[i]&~1;
        int size = ((data>>(7-i))&1);
        image_buffer[i] = size|image_buffer[i];

    }
    return e_success;
}*/

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    // write logic to encode the int
    for(int i=0;i<32;i++){
        imageBuffer[i] = imageBuffer[i]&~1;
        char bit = (size>>(31-i))&1;
        imageBuffer[i] = imageBuffer[i]|bit;
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //step 1 -> check open_files(encInfo) is returning e_success or not
            //no -> print error return e_failure
            //yes -> print success and goto next step
            if(open_files(encInfo)==e_failure){
                printf("Failed to open files.\n");
                return 1;
            }

    //step 2 -> check check_capacity(encInfo) is returning e_success or not
            //no -> print error return e_failure
            //yes -> print success and goto next step
            if(check_capacity(encInfo)==e_failure){
                printf("Error: failed in check_capacity\n");
                return 1;
            }

    //step 3 -> call copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)is returning e_success or not
            //no -> print error return e_failure
            //yes -> print success and goto next step
            if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure){
                printf("Error:Copying BMP header is failed\n");
                return 1;
            }

    //step 4 -> call encode_magic_string(MAGIC_STRING, encInfo)
            if(encode_magic_string(MAGIC_STRING,encInfo)==e_failure){
                printf("Error: in Encoding magic string failed\n");
                return e_failure;
            }
    //step 5 -> call encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo)
            if(encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo)==e_failure){
                printf("Error:Failed at encoding secret file extension size\n");
                return e_failure;
            }
    //step 6 -> call encode_secret_file_extn(encInfo -> extn_secret_file, encInfo)
            if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo)==e_failure){
                printf("Error:Failed at encode secret file extension\n");
                return e_failure;
            }
    //step 7 -> call encode_secret_file_size(encInfo ->  size_secret_file, encInfo)
            if(encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_failure){
                printf("Error:Failed at encoding secret file size\n");
                return e_failure;
            }
    //step 8 -> call encode_secret_file_data(encInfo)
            if(encode_secret_file_data(encInfo)==e_failure){
                printf("Error:Failed at encoding secret file data\n");
                return e_failure;
            }
    //step 9 -> copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)is returning e_success or not
            //no -> print error return e_failure
            //yes -> print success
            if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure){
                printf("Error:Failed at copy remaining data into stego\n");
                return e_failure;
            }

    return e_success;

}