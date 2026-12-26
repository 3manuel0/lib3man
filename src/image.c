#include "../includes/lib3man.h"

Image *image_load_pgm(const char * file){
    string_view sv_file = sv_from_cstr(file);
    if(!sv_ends_with(sv_file, ".pgm")){
        fprintf(stderr, "image doesn't end with `.pgm`\n");
        return NULL;
    }
    // printf("bool %u  sv_file_len %zu\n", sv_ends_with(sv_file, ".pgm"), sv_file.len);
    Buffer b = buffer_read_file(sv_file.str);
    string_view sig1 = sv_from_lit("P5");
    string_view sig2 = sv_from_lit("P2");
    string_view sv = buffer_get_next_sv_by_char(&b, '\n');
    // sv_println(sv);
    if(!sv_equal(&sv, &sig1) && !sv_equal(&sv, &sig2)){
        fprintf(stderr, "wrong signiture no (P5 or P2)!\n");
        return NULL;
    }
    sv_println(sv);
    // buffer_move_cursor(&b, 1);
    sv = buffer_get_next_sv_by_char(&b, '\n');
    sv_println(sv);
    sv = buffer_get_next_sv_by_char(&b, '\n');
    sv_println(sv);
    // sv = buffer_get_next_sv_by_char(&b, '\n');
    // sv_println(sv);
    return NULL;
}