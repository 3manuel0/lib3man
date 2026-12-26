#include "../includes/lib3man.h"

// TODO: TESTS FOR THIS FUNCTION
Buffer buffer_read_file(const char *file){
    assert(file != NULL);
    Buffer buff = {0};
    FILE * f = fopen(file, "rb");
    
    if(f == NULL){
        printf("FAILED TO OPEN THE FILE : %s\n", file);
        return buff;
    }

    fseek(f, 0, SEEK_END);
    buff.size = ftell(f);

    // handeling ftell returns an error
    if(buff.size == ULONG_MAX){
        printf("ftell ERORRED! IN FILE: %s\n", file);
        buff.size = 0;
        return buff;
    }

    if(buff.size == 0){
        printf("FILE IS EMPTY : %s\n", file);
        return buff;
    } 

    fseek(f, 0, SEEK_SET);
    buff.buf = malloc(buff.size);

    if(buff.buf == NULL){
        printf("BUFFER ALLOCATION FAILED WHEN READING : %s\n", file);
        return buff;
    } 

    size_t len = fread(buff.buf, sizeof(u8), buff.size, f);
    if(len != buff.size){
        printf("FAILED TO READ THE FILE : %s\n", file);
        free(buff.buf);
        return (Buffer){NULL, 0, 0};
    }
    buff.offset = 0;
    // printf("%zu\n", buff.size);
    fclose(f);
    return buff;
}

void * buffer_get_next_sz(Buffer * buffer, size_t size){
    assert(buffer->buf != NULL && buffer->size > 0);

    assert(buffer->offset + size <= buffer->size 
        && "Out of Buffer's range.\n"); // fixed bug we don't read the last byte
    
    void * ptr = buffer->buf + buffer->offset;
    buffer->offset += size;

    return ptr;
}

sv buffer_get_next_sv(Buffer * buffer, size_t len){
    assert(buffer->buf != NULL && buffer->size > 0);

    assert(buffer->offset + len <= buffer->size 
        && "Out of Buffer's range.\n"); // fixed bug we don't read the last byte
    string_view sv = (string_view) { (char *)buffer->buf + buffer->offset, len};
    buffer->offset += len;
    return sv;
}

sv buffer_get_next_sv_by_char(Buffer * buffer, char ch){
    assert(buffer->buf != NULL && buffer->size > 0);
    size_t len = 0;
    while(buffer->buf[buffer->offset + len] != ch && buffer->offset + len < buffer->size ){
        len++;
    }
    string_view sv = {(char *) (buffer->buf + buffer->offset), len};
    if(buffer->offset + len < buffer->size){

        buffer->offset += len + 1;
    }
    else{
        buffer->offset += len;
    }
    return sv;
}

void buffer_move_cursor(Buffer * buffer, size_t size){
    assert(buffer->buf != NULL && buffer->size > 0);
    if(buffer->offset + size <= buffer->size){
        buffer->offset += size; 
    }else{
        printf("MAX RANGE OF BUFFER REACHED!\n");
    }
}

void buffer_reset(Buffer * buffer){
    buffer->offset = 0;
}

size_t buffer_write_file(Buffer buffer, const char * file_name){
    assert(buffer.buf != NULL);
    FILE* f = fopen(file_name, "wb");

    if(f == NULL){
        printf("FAILED TO OPEN THE FILE : %s\n", file_name);
        return -1;
    }

    size_t len = fwrite(buffer.buf, sizeof(u8), buffer.size, f);

    if(len != buffer.size){
        printf("FAILED TO WRITE THE FILE : %s\n", file_name);
        fclose(f);
        return -1;
    }
    
    fclose(f);
    return len;
}

void buffer_free(Buffer *buffer){
    assert(buffer != NULL);
    assert(buffer->buf != NULL);
    free(buffer->buf);
    buffer->buf = NULL;
    buffer->size = 0;
}