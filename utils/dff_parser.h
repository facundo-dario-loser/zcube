#ifndef DFF_PARSER_H
#define DFF_PARSER_H

#include <stdint.h>

// note: header data is stored in little-endian
typedef struct dff_file_header_s {
    uint32_t file_id;
    uint32_t file_version;
    uint32_t min_loader_version;
    uint64_t bp_mem_offset;
    uint32_t bp_mem_size;
    uint64_t cp_mem_offset;
    uint32_t cp_mem_size;
    uint64_t xf_mem_offset;
    uint32_t xf_mem_size;
    uint64_t xf_regs_offset;
    uint32_t xf_regs_size;
    uint64_t frame_list_offset;
    uint32_t frame_count;
    uint32_t flags;
    uint64_t tex_mem_offset;
    uint32_t tex_mem_size;
    uint32_t mem1_size;
    uint32_t mem2_size;
    char     game_id[8];
    uint8_t  reserved[24];
} dff_file_header_t; 

void parse_dff_file_header(const char *dff_file_path, dff_file_header_t *dff_file_header);
void print_dff_file_header(dff_file_header_t *dff_file_header);

#endif // DFF_PARSER_H