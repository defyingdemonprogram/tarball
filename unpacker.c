#include <stdio.h>
#include <stddef.h>
#include <assert.h>

#define NOB_IMPLEMENTATION
#include "nob.h"

typedef struct {
    char bytes[512];
} Record;

typedef struct __attribute__((packed)) {
    char file_path[100];
    char file_mode[8];
    char owner_id[8];
    char group_id[8];
    char file_size[12];
    char modif_type[12];
    char checksum[8];
    char link;
    char name_linked_file[100];
    char padding[255];
} Header;

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <input_tar> <output>\n", program_name);
}

int main(int argc, char **argv) {

    const char *program_name = shift(argv, argc);
    if (argc <= 0) {
        print_usage(program_name);
        fprintf(stderr, "ERROR: no <tar> input is provided\n");
        return 1;
    }
    const char *input_path = shift(argv, argc);

    if (argc <= 0) {
        print_usage(program_name);
        fprintf(stderr, "ERROR: no output is provided\n");
    }
    const char *output_path = shift(argv, argc);

    String_Builder sb = {0};

    read_entire_file(input_path, &sb);
    printf("%s contains %zu bytes\n", input_path, sb.count);

    size_t records_count = sb.count / 512;
    printf("Total records: %zu\n", records_count);
    Header *records = (Header *)sb.items;


    while(records->file_path[0]) {
        size_t file_path_len = strlen(records->file_path);
        char *output_file_path = temp_sprintf("%s/%s", output_path, records->file_path);
        if (records->file_path[file_path_len - 1] == '/') {
            if (!mkdir_if_not_exists(output_file_path)) return 1;
            records += 1;
        } else {
            unsigned long long file_size = strtoull(records->file_size, NULL, 8);
            records += 1;
            if (!write_entire_file(output_file_path, records, file_size)) return 1;
            nob_log(INFO, "Created file: `%s`\n", output_file_path);
            records += (file_size + 511) / 512;
        }
    }

    return 0;
}
