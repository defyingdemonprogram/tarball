#include <stdio.h>

#define NOB_IMPLEMENTATION
#include "nob.h"
#include "tar.h"

typedef struct {
    Header *items;
    size_t count;
    size_t capacity;
} Headers;

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <output.tar>\n", program_name);
}

void octal_field(void *buf, size_t n, size_t value) {
    snprintf(buf, sizeof(buf), "%0*zo", (int)n, value);
}

int main(int argc, char **argv) {
    const char *program_name = shift(argv, argc);
    if (argc <= 0) {
        print_usage(program_name);
        fprintf(stderr, "ERROR: no output is provided\n");
        return 1;
    }

    const char *output_path = shift(argv, argc);
    const char *content = "Hello from the manually created file\n";
    size_t content_size = strlen(content);

    Headers headers = {0};
    Header header = {0};

    memset(header.checksum, ' ', sizeof(header.checksum));
    snprintf(header.file_path, sizeof(header.file_path), "single_file.txt");
    octal_field(header.file_size, sizeof(header.file_size)-1, content_size);
//    octal_field(header.file_mode, sizeof(header.file_mode), 0644);

    size_t checksum = 0;
    Record *record = (void *)&header;
    for (size_t i = 0; i < sizeof(record->bytes); ++i) {
        checksum += record->bytes[i];
    }
    octal_field(header.checksum, sizeof(header.checksum) - 1, checksum);

    da_append(&headers, header);

    memset(&header, 0, sizeof(header));
    memcpy(&header, content, content_size);
    da_append(&headers, header);

    for (size_t i=0; i < 2; ++i) {
        memset(&header, 0, sizeof(header));
        da_append(&headers, header);
    }
    if (!write_entire_file(output_path, headers.items, headers.count*sizeof(*headers.items))) return 1;
    nob_log(INFO, "created tar file: %s", output_path);

    return 0;
}
