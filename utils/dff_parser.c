#include "dff_parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

uint32_t read32_little_endian_from_file(FILE *f) {
    uint8_t buffer[4];

    for (int i = 0; i < 4; i++) {
        fread(&buffer[i], 1, 1, f);
    }

    return (uint32_t)buffer[0]         | 
           ((uint32_t)buffer[1] << 8)  | 
           ((uint32_t)buffer[2] << 16) | 
           ((uint32_t)buffer[3] << 24); 
}

uint64_t read64_little_endian_from_file(FILE *f) {
    uint8_t buffer[8];

    for (int i = 0; i < 8; i++) {
        fread(&buffer[i], 1, 1, f);
    }

    return (uint64_t)buffer[0]         | 
           ((uint64_t)buffer[1] << 8)  | 
           ((uint64_t)buffer[2] << 16) | 
           ((uint64_t)buffer[3] << 24) | 
           ((uint64_t)buffer[4] << 32) | 
           ((uint64_t)buffer[5] << 40) | 
           ((uint64_t)buffer[6] << 48) | 
           ((uint64_t)buffer[7] << 56);
}

void parse_dff_file_header(const char *dff_file_path, dff_file_header_t *dff_file_header) {
    FILE *f = fopen(dff_file_path, "rb");
    
    if (!f) {
        printf("[dff_parser::parse_ff_file]: couldn't open file '%s'\n", dff_file_path);
        exit(EXIT_FAILURE);
    }

    dff_file_header->file_id            = read32_little_endian_from_file(f);
    dff_file_header->file_version       = read32_little_endian_from_file(f);
    dff_file_header->min_loader_version = read32_little_endian_from_file(f);
    dff_file_header->bp_mem_offset      = read64_little_endian_from_file(f);
    dff_file_header->bp_mem_size        = read32_little_endian_from_file(f);
    dff_file_header->cp_mem_offset      = read64_little_endian_from_file(f);
    dff_file_header->cp_mem_size        = read32_little_endian_from_file(f);
    dff_file_header->xf_mem_offset      = read64_little_endian_from_file(f);
    dff_file_header->xf_mem_size        = read32_little_endian_from_file(f);
    dff_file_header->xf_regs_offset     = read64_little_endian_from_file(f);
    dff_file_header->xf_regs_size       = read32_little_endian_from_file(f);
    dff_file_header->frame_list_offset  = read64_little_endian_from_file(f);
    dff_file_header->frame_count        = read32_little_endian_from_file(f);
    dff_file_header->flags              = read32_little_endian_from_file(f);
    dff_file_header->tex_mem_offset     = read64_little_endian_from_file(f);
    dff_file_header->tex_mem_size       = read32_little_endian_from_file(f);
    dff_file_header->mem1_size          = read32_little_endian_from_file(f);
    dff_file_header->mem2_size          = read32_little_endian_from_file(f);
    
    fread(&dff_file_header->game_id, 1, 8, f);
    fread(&dff_file_header->reserved, 1, 24, f);

    fclose(f);
}

void print_dff_file_header(dff_file_header_t *dff_file_header) {
    printf("DFF_FILE_HEADER_DATA:       INFO\n");
    printf("file id:            0x%08x magic number\n", dff_file_header->file_id);
    printf("file version:       %u format version\n",  dff_file_header->file_version);
    printf("min loader version: %u minimum required version to read\n", dff_file_header->min_loader_version);
    printf("bp mem offset:      %lu offset in file where bp registers begin\n", dff_file_header->bp_mem_offset);
    printf("bp mem size:        %u amount of stored bp registers\n", dff_file_header->bp_mem_size);
    printf("cp mem offset:      %lu offset in file where cp registers begin\n", dff_file_header->cp_mem_offset);
    printf("cp mem size:        %u amount of stored cp registers\n", dff_file_header->cp_mem_size);
    printf("xf mem offset:      %lu offset in file where intenal xf memory begins\n", dff_file_header->xf_mem_offset);
    printf("xf mem size:        %u amount of u32 words in xf memory\n", dff_file_header->xf_mem_size);
    printf("xf regs offset:     %lu offset in file where xf registers begins\n", dff_file_header->xf_regs_offset);
    printf("xf regs size:       %u amount of stored xf registers\n", dff_file_header->xf_regs_size);
    printf("frame list offset   %lu offset in file where the headers array of each frame begins\n", dff_file_header->frame_list_offset);
    printf("frame count:        %u total number of frames recorded in the file\n", dff_file_header->frame_count);
    printf("flags:              %u 0: gamecube, 1: wii\n", dff_file_header->flags);
    printf("tex mem offset:     %lu offset in file where TMEM begins\n", dff_file_header->tex_mem_offset);
    printf("tex mem size:       %u number in bytes of TMEM\n", dff_file_header->tex_mem_size);
    printf("mem1 size:          %u number in bytes of main ram\n", dff_file_header->mem1_size);
    printf("mem2 size:          %u number in bytes of secondary ram\n", dff_file_header->mem2_size);
    printf("game id:            %s\n", dff_file_header->game_id);
}
