#include <stdio.h>
#include <stdlib.h>
#include "utils/dff_parser.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("no path to the '.dff' file was provided\n");
        printf("use: ./zcube path_to_dff_file\n");
        exit(EXIT_FAILURE);
    }

    char *dff_file_path = argv[1];

    dff_file_header_t dff_file;

    parse_dff_file_header(dff_file_path, &dff_file);
    print_dff_file_header(&dff_file);

    return 0;
}
