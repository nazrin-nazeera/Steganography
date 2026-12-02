#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if ((strstr(argv[2],".bmp")) != NULL)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }
    decInfo->sec_text_fname = argv[3];
    return e_success;
}
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"r");
    if(decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == e_success)
    {
        printf("Open files Successfull\n");
        fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
        if(decode_magic_string(MAGIC_STRING, decInfo) == e_success)
        {
            printf("Decoded magic string Sucessfull\n");
            if(decode_secret_file_extn_size(decInfo) == e_success)
            {
                printf("Decoded extn size Successfull\n");
                printf("extn size = %u\n",decInfo->extn_size);
                if(decode_secret_file_extn(decInfo) == e_success)
                {
                    printf("Decoded extn Successfull\n");
                    printf("extn = %s\n",decInfo->extn_output_file);
                    if(decode_secret_file_size(decInfo) == e_success)
                    {
                        printf("Decoded secret file size successfully\n");
                        printf("size = %u\n",decInfo->size_sec_file);
                        if(decode_secret_file_data(decInfo) == e_success)
                        {
                            printf("Decoded secret file data Successfull\n");
                            fclose(decInfo->fptr_sec_file);
                            fclose(decInfo->fptr_stego_image);
                        }
                        else
                        {
                            return e_failure;
                        }
                    }
                    else
                    {
                        return e_failure;
                    }
                }
                else
                {
                    return e_failure;
                }
            }
            else
            {
                return e_failure;
            }
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }
    return e_success;
}  
Status decode_byte_to_lsb(char *data, char *image_buffer)
{
    int i;
    *data = 0;
    for(i = 0; i < 8; i++)
    {
        if (image_buffer[i] & 1)        
        {
            *data = *data | (1<<i);   
        }
        else
        {
            *data = *data | (0<<i);
        }
    }
    return e_success;
}
Status decode_data_from_image(char *data, int size,FILE *fptr_stego_image)
{
    int i;
    char buffer[8];
    for(i = 0; i < size; i++)
    {
        fread(buffer, 8, 1, fptr_stego_image);
        if (decode_byte_to_lsb(&data[i], buffer) != e_success)
        {
            return e_failure;
        }
    }
    data[size] = '\0';
    return e_success;
}
Status decode_magic_string(char* d_magic_string,DecodeInfo* decInfo)
{
    if((decode_data_from_image(decInfo->magic, strlen(d_magic_string), decInfo->fptr_stego_image))==e_success)
    {
        if (strcmp(decInfo->magic,d_magic_string) != 0)
        {
            printf("ERROR: this picture has no hidden data\n");
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }
    return e_success;
}
Status decode_lsb_to_int(uint* data,char* img_buffer)
{
    int i;
    *data = 0;
    for(i = 0; i < 32; i++)
    {
        if(img_buffer[i] & 1)        
        {
            *data = *data | (1<<i);   
        }
        else
        {
            *data = *data | (0<<i);
        }
    }
    return e_success;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    if (decode_lsb_to_int(&decInfo->extn_size, buffer) != e_success)
    {
        return e_failure;
    }
    return e_success;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    if (decode_data_from_image(decInfo->extn_output_file, decInfo->extn_size, decInfo->fptr_stego_image) != e_success)
    {
        return e_failure;
    }
    char *ext;
    if (decInfo->sec_text_fname != NULL)
    {
        ext = strchr(decInfo->sec_text_fname, '.');
        if (ext != NULL )
        { 
            if(strcmp(ext, decInfo->extn_output_file) == 0)
            {
                strcpy(decInfo->sec_out_fname, decInfo->sec_text_fname);
            }
            else
            {
                strcpy(decInfo->sec_out_fname, decInfo->sec_text_fname);
                ext = strchr(decInfo->sec_out_fname, '.');
                if (ext != NULL)
                {
                    *ext = '\0';
                }
                strcat(decInfo->sec_out_fname, decInfo->extn_output_file);
            }
        }
        else
        {
            strcpy(decInfo->sec_out_fname, decInfo->sec_text_fname);
            strcat(decInfo->sec_out_fname, decInfo->extn_output_file);
        }
    }
    else
    {
        strcpy(decInfo->sec_out_fname, "default");
        strcat(decInfo->sec_out_fname, decInfo->extn_output_file);
    }
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    if (decode_lsb_to_int(&decInfo->size_sec_file, buffer) != e_success)
    {
        return e_failure;
    }
    return e_success;
}
Status decode_secret_file_data(DecodeInfo* decInfo)
{
    int i;
    char buffer[8];
    decInfo->fptr_sec_file = fopen(decInfo->sec_out_fname, "w");
    if (decInfo->fptr_sec_file == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->sec_out_fname);
        return e_failure;
    }
    for (i = 0;i<decInfo->size_sec_file; i++)
    {
        fread(buffer,8,1,decInfo->fptr_stego_image);
        if (decode_byte_to_lsb(&decInfo->secret_ch,buffer)!=e_success)
        {
            return e_failure;
        }
        fwrite(&decInfo->secret_ch,1,1,decInfo->fptr_sec_file);
    }
    return e_success;
    
}