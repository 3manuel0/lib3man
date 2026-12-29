#include "../includes/lib3man.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void width_height_from_sv(string_view sv, u32 *w, u32 *h);

PnmIamge *image_load_pgm(const char * file){
    string_view sv_file = sv_from_cstr(file);
    if(!sv_ends_with(sv_file, ".pgm")){
        fprintf(stderr, "image_load_pgm image doesn't end with `.pgm`\n");
        return NULL;
    }
    // printf("bool %u  sv_file_len %zu\n", sv_ends_with(sv_file, ".pgm"), sv_file.len);
    Buffer b = buffer_read_file(sv_file.str);
    string_view sig1 = sv_from_lit("P5");
    string_view sig2 = sv_from_lit("P2");
    string_view sv = buffer_get_next_sv_by_char(&b, '\n');
    // sv_println(sv);
    if(!sv_equal(&sv, &sig1) && !sv_equal(&sv, &sig2)){
        fprintf(stderr, "image_load_pgm : wrong signiture no (P5 or P2)!\n");
        return NULL;
    }
    sv_println(sv);
    // buffer_move_cursor(&b, 1);
    // the "width height"
    sv = buffer_get_next_sv_by_char(&b, '\n');
    sv_println(sv);
    PnmIamge *img = malloc(sizeof(PnmIamge));
    int w,h;
    width_height_from_sv(sv, &img->width, &img->height);
    printf("w = %d h = %d \n", w, h);
    //assuming 255 for now 
    img->channels = 1;
    img->data = b.buf + b.offset;// this temperary stupid idea to fix later
    sv = buffer_get_next_sv_by_char(&b, '\n');
    sv_println(sv);
    // sv = buffer_get_next_sv_by_char(&b, '\n');
    // sv_println(sv);
    return NULL;
}

void width_height_from_sv(string_view sv, u32 *w, u32 *h){
    int a = 0;
    for(size_t i = 0; i < sv.len; i++){
        if(sv.str[i] >= '0' && sv.str[i] <= '9'){
            // printf("sv.str[i]= %c\n", sv.str[i]);
            a *= 10;
            a += sv.str[i] - '0';
            // printf("a= %d\n", a);
        }else if(sv.str[i] == ' '){
            // printf("w= %d\n", a);
            *w = a;
            a = 0;
        }else{
            fprintf(stderr, "width and height are not numbers!\n");
        }
    }
    *h = a;
    printf("h= %d\n", a);
}