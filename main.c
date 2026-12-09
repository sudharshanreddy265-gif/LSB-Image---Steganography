#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include<string.h>

OperationType check_operation_type(char *);

int main(int argc, char *argv[]) // .aout -e <source_file> <secret_data_file> <optional>
{
    //step 1 -> check check_operation_type(argv[1]) is returning e_encode or not
        // yes -> EncodeInfo encInfo;
            // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
                // failure -> print error msg and stop
                // success -> print success msg 
                            // check do_encoding(&encInfo) is returning e_success or e_failure
                                    // failure -> print error msg and stop
                                    // success -> print success msg and stop
        if(argc<3){
            printf("insufficent arguments.\n\n");
            printf("-->follow these commands for encoding.\n");
            printf(" %s -e input.bmp secretfile.txt output.bmp\n",argv[0]);
            printf("-->Follow these commands for decoding.\n");
            printf(" %s -d input.bmp\n",argv[0]);
            return 1;
        }
        int op_type = check_operation_type(argv[1]);
        if(op_type==e_encode){
            if(argc<4 || argc>5){
                printf("Error: for encoding 5 arguments are required\n");
                printf("--> %s -e input.bmp secretfile.txt output.bmp\n",argv[0]);
                return 1;
            }
            printf("Encoding is starting.....\n");
            //declare structure variable it holds all the information

            struct _EncodeInfo EncodeInfo;
            int status =  read_and_validate_encode_args(argv,&EncodeInfo);

            if(status==e_success){
                printf("encoding is started successfully\n");
                do_encoding(&EncodeInfo);

            }else if(status==e_failure){
                printf("error occured during validation\n");
                return 1;

            }

        }else if(op_type==e_decode){
            if(argc<3 || argc>4){
                printf("Error : Invalid arguments are given for decoding\n");
                return 1;
            }
            printf("Decoding is start\n");
            DecodeInfo decInfo;

            int status = read_and_validate_encode_args(argv,&decInfo);
            if(status==e_success){
                printf("Validation completed successfully\n");
                if(do_decoding(&decInfo)==e_success){
                    printf("Decoding is completed successfully\n");
                }else{
                    printf("Error:Decoding failed\n");
                    return 1;
                }
            }else{
                printf("Error:Decoding Validation failed\n");
                return 1;
            }
            
        }
        
}
OperationType check_operation_type(char *symbol)
{
    
    if(strcmp(symbol,"-e")==0){
        return e_encode;
    }else if(strcmp(symbol,"-d")==0){
        return e_decode;
    }else{
        return e_unsupported;
    }
    //step 1 -> check symbol is -e or not
        // yes -> return e_encode
    // step 2 -> check symbol is -d or not
        // yes -> return e_decode

    // return e_unsupported

}
