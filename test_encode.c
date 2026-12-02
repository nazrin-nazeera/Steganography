#include <stdio.h>
#include "encode.h"
#include "decode.h"     
#include "types.h"
#include <string.h>

int main(int argc,char* argv[])
{
    EncodeInfo encode;
    DecodeInfo decode;    
    if (argc < 2)
    {
        printf("Error: Please pass -e or -d\n");
        return 0;
    }
    int ret = check_operation_type(argv);
    if ( ret == e_encode)
    {
        printf("Selected Encoding\n");
        if(argc < 4)        
        {
            printf("Error :Encoding needs ./a.out,-e,beautiful.bmp,secret.txt\n");
            return 0;
        }
        if ((read_and_validate_encode_args(argv, &encode)) == e_success)
        {
            printf("Read and validate Success\n");
            if((do_encoding(&encode))==e_success)
            {
                printf("Encoding successfull\n");
            }
            else
            {
                printf("Encoding failed\n");
            }
        }
        else               
        {
            printf("Read and validate Failure\n");
            return 0;
        }
    }
    else if ( ret == e_decode)
    {
        printf("Selected Decoding\n");
        if (argc < 3)      
        {
            printf("Error :Decoding needs ./a.out,-d,default.bmp\n");
            return 0;
        }
        if ((read_and_validate_decode_args(argv,&decode)) == e_success)
        {
            printf("Read and validate Success\n");
            if ((do_decoding(&decode)) == e_success)
            {
                printf("Decoding successfull\n");
            }
            else
            {
                printf("Decoding failed\n");
            }
        }
        else
        {
            printf("Read and validate Failure\n");
            return 0;
        }
    }
    else
    {
        printf("Invalid Option\n");
    }
    return 0;
}
OperationType check_operation_type(char *argv[])
{
    if ((strcmp(argv[1], "-e")) == 0)
    {
        return e_encode;
    }
    else if ((strcmp(argv[1], "-d")) == 0)
    {
        return e_decode;
    }
    return e_unsupported;
}
    