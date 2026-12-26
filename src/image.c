#include "../includes/lib3man.h"
#include <stdio.h>

Image *image_load_pgm(const char * file){
    string_view sv_file = sv_from_cstr(file);
    if(!sv_ends_with(sv_file, ".pgm")){
        fprintf(stderr, "image doesn't end with `.pgm`\n");
        return NULL;
    }
    // printf("bool %u  sv_file_len %zu\n", sv_ends_with(sv_file, ".pgm"), sv_file.len);
    Buffer b = buffer_read_file(sv_file.str);
    string_view sv = buffer_get_next_sv(&b, 2);
    sv_println(sv);
    buffer_move_cursor(&b, 1);
    sv = buffer_get_next_sv(&b, 7);
    sv_println(sv);
    return NULL;
}