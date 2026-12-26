#include "../includes/lib3man.h"
#include <stdio.h>

Image *image_load_pgm(const char * file){
    string_view sv_file = sv_from_cstr(file);
    if(sv_ends_with(sv_file, ".pgm")){
        fprintf(stderr, "image doesn't end with `.pgm`");
        return NULL;
    }
    printf("bool %u  sv_file_len %zu\n", sv_ends_with(sv_file, ".pgm"), sv_file.len);
    Buffer b = buffer_read_file(sv_file.str);
    printf("file_size : %zu\n", b.size);
    if(b.size >= 15){
        fwrite(b.buf, 1, 15, stdout);
    }
    return NULL;
}