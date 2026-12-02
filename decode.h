#ifndef DECODE_H
#define DECODE_H

#include "types.h"

#define DECODE_EXTN_BUFF 4   

typedef struct _DecodeInfo
{
    
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char magic[3];

    uint extn_size;                
    char extn_output_file[DECODE_EXTN_BUFF];   
    uint size_sec_file;  
    
    FILE *fptr_sec_file;
    char *sec_text_fname;             
    char sec_out_fname[50]; 
    char secret_ch;           
    

} DecodeInfo;

OperationType check_operation_type(char *argv[]);
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_byte_to_lsb(char *data, char *image_buffer);
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image);
Status decode_magic_string(char* d_magic_string,DecodeInfo* decInfo);
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_lsb_to_int(uint* data,char* image_buffer);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo* decInfo);
#endif