#include "../includes/lib3man.h"
#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// Important replaced wirte with fwrite :
// 1- for buffering meaning printing is faster
// 2- compatibility with windows 
// TODO: sv inside areanaList

// string View functions ##################################################################
// creating a sv from const char *
sv sv_from_cstr_sz(const char *str, size_t size){
    if(str == NULL) return (sv){.str = NULL, .len = 0};
    return (sv){.str = (char*) str, .len = size};
}

bool sv_eq_cstr(string_view sv, const char *str){
    if(sv.str == NULL || sv.len == 0 || str == NULL)
        return false;

    size_t i = 0;

    for(; i < sv.len; i++){
        if(str[i] == 0) return false;
        if(sv.str[i] != str[i]) return false;
    }

    if(str[i] != 0) 
        return false;
    
    return true;
}

u32 sv_hash32(string_view sv){
    u32 hash = FNV32_OFFSET_BASIS;

    if(sv.len == 0 && sv.str != NULL) return hash;

    for(size_t i = 0; i < sv.len; i++){
        hash  ^= (u8)sv.str[i];
        hash *= FNV32_PRIME;
    }
    return hash;
}

sv sv_from_cstr(const char *str){
    assert(str != NULL);
    size_t size = strlen(str);
    return (sv){.str = (char*) str, .len = size};
}

sv sv_from_sb(const sb *sb){
    assert(sb != NULL);
    assert(sb->str != NULL && sb->len > 0);
    return (sv){.str = sb->str, .len = sb->len};
}

// returns the number of sub strings (string_views)
size_t sb_split_svs_char(const sb * sb, char delimiter, sv * sv_arr /* can be NULL*/, size_t sv_arr_len /* can be 0*/){
    assert(sb != NULL);
    if(delimiter == 0 || sb->str == NULL || sb->len == 0) return 0;
    
    size_t count = 0;
    if(sv_arr == NULL || sv_arr_len == 0){
        for(size_t i = 0; i < sb->len; i++){ // it had a bug needed the len not the capacity
            if(sb->str[i] == delimiter) count++;
        }
        count++;
    }else{
        size_t len = 0;
        char * tmp = sb->str;
        size_t total = 0;
        for(size_t i = 0; i < sv_arr_len; i++){
            while(tmp[len] != delimiter && total < sb->len){ // stupid logic bug by me was || instead of &&
                len++;
                total++;
            }
            sv_arr[i].str = tmp;
            sv_arr[i].len = len;
            tmp += len;
            len = 0;
        }
        if(total < sb->len){
            for(size_t i = 0; i < sb->len; i++){ // had the same bug as above
                if(sb->str[i] == delimiter) count++;
            }
            count++;
        }
    }

    return count;
}

bool sv_equal(const sv *sv1, const sv *sv2){
    assert(sv1 != NULL && sv2 != NULL);
    if(sv1->len != sv2->len) return false;
    for(size_t i = 0; i < sv1->len; i++){
        if(sv1->str[i] != sv2->str[i]) return false;
    }
    return true;
}

i64 sv_find_char(string_view sv, char c){
    if(sv.len == 0 || sv.str == NULL){
        return -1;
    }

    for(size_t i = 0; i < sv.len; i++){
        if(sv.str[i] == c){
            return i;
        }
    }

    return -1;
}

u64 sv_count_char(string_view sv, char ch){
    assert(sv.str != NULL);
    u64 count = 0;

    for(size_t i = 0; i < sv.len; i++){
        if(sv.str[i] == ch) 
            count++;
    }

    return count;
}

i64 sv_index_of(string_view sv, char * s){
    assert(sv.str != NULL);
    size_t str_len = strlen(s);
    size_t eq = 0;
    for(size_t i = 0; i < sv.len; i++){
        if(sv.str[i] == s[0]){
            eq = 1;
            for(size_t j = 1; j < str_len && i + j < sv.len; j++){
                if(sv.str[i + j] == s[j]){
                    eq ++;
                }
            }
            if(eq == str_len) return i;
        }
    }

    return -1;
}

bool sv_to_int64(const sv *sv, i64 *out){
    assert(sv != NULL);
    assert(sv->str != NULL && sv->len > 0);

    if(sv->len > 20) return false;
    if(sv->len == 20 && (sv->str[0] != '-' && sv->str[0] != '+'))// fixed a logical bug
        return false;
    i64 temp = 0;
    u32 i = 0;
    u8 is_negative = 0;

    if(sv->str[0] == '-'){
        is_negative = 1;
        i++;
    }else if(sv->str[0] == '+'){
        i++;
    }else if(sv->str[0] < '0' || sv->str[0] > '9') return false;

    for( ; i < sv->len; i++){
        if(sv->str[i] < '0' || sv->str[i] > '9') return false;
        temp *=  10;
        temp += sv->str[i] - '0';
    }
    
    if(!is_negative && temp < 0) return false;
    if(is_negative) temp = -temp;
    if(is_negative && temp > 0) return false;

    if(out != NULL)
        *out = temp;

    return true;
}

bool sv_to_int32(const sv *sv, i32 *out){
    assert(sv != NULL);
    assert(sv->str != NULL && sv->len > 0);

    if(sv->len > 11) return false;
    if(sv->len == 11 && (sv->str[0] != '-' && sv->str[0] != '+'))// logical bug
        return false;
    
    i32 temp = 0;
    u32 i = 0;
    u8 is_negative = 0;

    if(sv->str[0] == '-'){
        is_negative = 1;
        i++;
    }else if(sv->str[0] == '+'){
        i++;
    }
    else if(sv->str[0] < '0' || sv->str[0] > '9') return false;

    for( ; i < sv->len; i++){
        if(sv->str[i] < '0' || sv->str[i] > '9') return false;
        temp *=  10;
        temp += sv->str[i] - '0';
    }
    
    if(!is_negative && temp < 0) return false;
    if(is_negative) temp = -temp;
    if(is_negative && temp > 0) return false;

    if(out != NULL)
        *out = temp;

    return true;
}

bool sv_to_float64(const sv *sv, f64 *out){
    assert(sv != NULL);
    assert(sv->str != NULL && sv->len > 0);
    if(sv->len == 1 && (*sv->str < '0' || *sv->str > '9')) return false;
    u32 i = 0;
    u8 is_negative = 0;
    f64 temp = 0.0;
    f64 exponent = 1.0;
    // printf("-------------------------------------------\n");
    if( sv->str[0] == '+'){
        i++;
    }else if(sv->str[0] == '-'){
        is_negative = 1;
        i++;
    }
    
    
    for(;i < sv->len; i++){
        if(sv->str[i] < '0' || sv->str[i] > '9')
            break;
        temp *= 10;
        temp += sv->str[i] - '0';
    }

    // sv_println(sv);
    // printf("break was in %c | f64 = %.8lf\n", sv->str[i], temp);
    if(i >= sv->len){
        if(out != NULL)
            *out = is_negative ? -temp : temp;
        return true;
    }

    if(sv->str[i] == '.') i++;
    // else return false;

    for(f64 t = 10.0;i < sv->len; i++){
        if(sv->str[i] < '0' || sv->str[i] > '9')
            break;
        temp += (sv->str[i] - '0') / t;
        t*=10.0;
    }
    // printf("break was in %c | f64 = %.8lf\n", sv->str[i], temp);
    
    // TODO: DO MORE TESTS AND FIXES
    if(i < sv->len){

        if(sv->str[i] != 'e' && sv->str[i] != 'E') return false;
        i++;
        u8 neg = 0;
        int exp = 0;

        // printf("sign = %c\n", sv->str[i]);

        if(sv->str[i] == '+'){
            neg = 0;
            i++;

        }else if(sv->str[i] == '-'){
            neg = 1;
            i++;

        }else if(sv->str[i] >= '0' && sv->str[i] <= '9'){
            neg = 0;
        }
        else return false;

        for( ; i < sv->len; i++){
            if(sv->str[i] < '0' || sv->str[i] > '9') return false;
            exp *=  10;
            exp += sv->str[i] - '0';
        }

        // exponent = neg ? pow(10, -exp) : pow(10, exp);
        // no need for pow I don't want to link with math (-lm)
        if(neg){
            while (exp > 0) { exponent /= 10;
                exp--;
            }
        }else{
            while (exp > 0) { exponent *= 10;
                exp--;
            }
        }
        // printf(" exp = %d exponent = %lf f64 = %lf\n", exp, exponent, temp * exponent);
    }

    if( out != NULL){
        if(exponent != 0.0)
            *out = temp * exponent;
        else
            *out = temp;

        if(is_negative) *out = -*out;
    }
    return true;
}

bool sv_starts_with(string_view sv, const char * str){
    assert(str != NULL);
    size_t i = 0;
    while(str[i]){
        if(i >= sv.len) 
            return false;
        if(str[i] != sv.str[i]) 
            return false;
        i++;
    }
    return true;
}

bool sv_ends_with(string_view sv, const char * str){
    assert(str != NULL);
    size_t endlen = strlen(str);
    // printf("endlen = %zu\n", endlen);
    if(sv.len < endlen)
        return false;

    ssize_t i = endlen-1;
    size_t j = 1;
    while(i >= 0){
        // printf("sv.str[sv.len - j] = %c str[i] = %c\n", sv.str[sv.len - j], str[i]);
        if(sv.str[sv.len - j] != str[i]){
            return false;
        }
        // printf("endlen = %zu\n", i);
        i--;
        j++;
        // printf("endlen-- = %zu\n", i);
    }
    return true;
}

void sv_println(string_view sv){
    if(sv.str == NULL || sv.len == 0){
        fwrite("EMPTY_STRING_VIEW\n", 1, 18, stdout);
        return;
    }
    fwrite(sv.str, 1, sv.len,stdout);
    fwrite("\n", 1, 1,stdout);
    // write(1, (char *)s->str, s->len); // write is too slow no buffering
    // write(1, "\n", 1);
}

void sv_print(string_view sv){
    if(sv.str == NULL || sv.len == 0){
        fwrite("EMPTY_STRING_VIEW", 1, 17, stdout);
        return;
    }
    fwrite(sv.str, 1, sv.len,stdout);
    // write(1, (char *)s->str, s->len); // write is too slow no buffering
}

void sv_fwrite(string_view sv, FILE *stream){
    if(sv.str == NULL || sv.len == 0) return;
    fwrite(sv.str, 1, sv.len,stream);
}

// string buffer functions ##################################################################

//create a an empty sb size is 0
sb create_sb_empty(size_t cap){
    assert(cap > 0);
    char *temp = malloc(cap);
    if(temp == NULL){
        return (sb){NULL, 0, 0};
    }
    return (sb){.str = temp, 0, cap };
}

// creating a sb from char *
sb sb_from_cstr(const char *str){
    assert(str != NULL);
    size_t len = strlen(str);

    if(len == 0){
        fprintf(stderr, "sb_from_cstr Failed, str has len = 0\n");
        return (sb){.str = NULL, .len = 0, .cap = 0};
    }

    size_t cap = len * 2;
    char *temp = malloc(cap);

    if(temp == NULL){
        fprintf(stderr, "Error, Allocation Failed");
        return (sb){.str = NULL, .len = 0, .cap = 0};
    }
    memcpy(temp, str, len);
    return (sb){.str = temp, .len = len, .cap = cap};
}

sb create_sb_inside_arenaList(ArenaList **arenaList, size_t cap){
    assert(arenaList != NULL && cap != 0);
    char *temp = arenaList_Alloc(arenaList, cap);
    if(temp == NULL){
        fprintf(stderr, "Error, Allocation Failed");
        return (sb){.str = NULL, .len = 0, .cap = 0};
    }
    return (sb){.str = temp, .len = 0, .cap = cap};
}


// TODO TEST THESE SB FUNCTIONS
sb sb_arenaList_from_cstr_sz(ArenaList **arenaList, const char *str, size_t size){
    assert(arenaList != NULL && str != NULL && size > 0);
    size_t cap = size * 2;
    char *temp = arenaList_Alloc(arenaList, cap);
    if(temp == NULL){
        fprintf(stderr, "Error, Allocation Failed");
        return (sb){.str = NULL, .len = 0, .cap = 0};
    }
    memcpy(temp, str, size);
    return (sb){.str = temp, .len = size, .cap = cap};
}

int sb_arenaList_push_cstr_sz(ArenaList **arenaList, sb *sb, const char *str, size_t size){
    assert(sb != NULL && str != NULL && size > 0);

    if(sb->str == NULL || sb->cap == 0){
        fprintf(stderr, "Erorr, Invalid String Buffer\n");
        return str_err;
    }

    if(sb->cap > sb->len + size){
        memcpy(sb->str+sb->len, str, size);
        sb->len += size;
    }else{
        size_t temp_cap = sb->cap;

        while (temp_cap <= size + sb->len) {
            temp_cap = sb->cap * 2;
        } 

        char * temp  = arenaList_Realloc(arenaList, sb->str, sb->cap, temp_cap);
        if(temp == NULL){
            fprintf(stderr, "Erorr, Realocation Failed\n");
            return str_fail;
        }

        sb->cap = temp_cap;
        sb->str = temp;
        memcpy(sb->str+sb->len, str, size);
        sb->len += size;
    }

    return str_succ;
}

// TODO FIX THIS 
int sb_arenaList_push_sv(ArenaList **arenaList, sb *sb, sv sv){
    assert(sb != NULL && sv.str != NULL);

    if(sb->str == NULL || sb->cap == 0){
        fprintf(stderr, "Erorr, Invalid String Buffer\n");
        return str_err;
    }

    if(sb->cap > sb->len + sv.len){
        memcpy(sb->str+sb->len, sv.str, sv.len);
        sb->len += sv.len;
    }else{
        size_t temp_cap = sb->cap;

        while (temp_cap <= sv.len + sb->len) {
            temp_cap = sb->cap * 2;
        }

        char * temp  = arenaList_Realloc(arenaList, sb->str, sb->cap, temp_cap);
        if(temp == NULL){
            fprintf(stderr, "Erorr, Realocation Failed\n");
            return str_fail;
        }
        sb->cap = temp_cap;
        sb->str = temp;
        memcpy(sb->str+sb->len, sv.str, sv.len);
        sb->len += sv.len;
    }

    return str_succ;
}

int sb_cat(sb *dest, sb *src){
    assert(dest != NULL && src != NULL);
    assert(src->str != NULL && dest->str != NULL && src->len > 0 && dest->len > 0);
   
    if(dest->cap <= dest->len + src->len){
        size_t temp_len = (dest->len + src->len);
        size_t temp_cap = dest->cap;

        while(temp_cap <= dest->len + src->len){
            temp_cap *= 2;
        }

        char * temp_str = realloc(dest->str, temp_cap);
        if(temp_str == NULL){
            fprintf(stderr, "Error, allocation failed");
            return str_err;
        }
        dest->str = temp_str;
        memcpy(&dest->str[dest->len],src->str , src->len);
        dest->len = temp_len;
        dest->cap = temp_cap;
        sb_free(src);
        return str_succ;
    }
    memcpy(&dest->str[dest->len],src->str , src->len);
    dest->len += src->len;
    sb_free(src);
    return str_succ;
}

sb sb_from_sv(const sv *sv){
    assert(sv != NULL);
    assert(sv->len > 0 && sv->str != NULL);

    size_t temp_cap = sv->len * 2;
    char * temp = malloc(temp_cap);

    if(temp == NULL){
        fprintf(stderr, "Error, String Allocation Failed\n");
        return (sb){.str = NULL, .len = 0, .cap = 0};
    }

    memcpy(temp, sv->str, sv->len);
    
    return (sb){.str = temp, .len = sv->len, .cap = temp_cap};
}

int sb_push_sv(sb *sb, const sv *sv){
    assert(sb != NULL && sv != NULL);
    assert(sb->str != NULL && sv->str != NULL && sb->cap > 0);

    if(sb->cap > sb->len + sv->len){
        memcpy(sb->str+sb->len, sv->str, sv->len);
        sb->len += sv->len;
    }else{
        size_t temp_cap = sb->cap;

        while(temp_cap <= sb->len + sv->len){
            temp_cap *= 2;
        }

        char * s  = realloc(sb->str, temp_cap);
        if(s == NULL){
            fprintf(stderr, "Erorr, Realocation Failed\n");
            return str_fail;
        }
        sb->cap = temp_cap;
        sb->str = s;
        memcpy(sb->str+sb->len, sv->str, sv->len);
        sb->len += sv->len;
    }

    return str_succ;
}

int sb_push_cstr(sb *sb, const char *str){
    assert(sb != NULL && str != NULL);
    assert(sb->str != NULL && sb->cap > 0);

    size_t str_len = strlen(str);
    if(sb->cap > sb->len + str_len){
        memcpy(sb->str+sb->len, str, str_len);
        sb->len += str_len;
    }else{
        size_t temp_cap = sb->cap;

        while(temp_cap <= sb->len + str_len){
            temp_cap *= 2;
        }

        char * s  = realloc(sb->str, temp_cap);
        if(s == NULL){
            fprintf(stderr, "Erorr, Realocation Failed\n");
            return str_fail;
        }
        sb->cap = temp_cap;
        sb->str = s;
        memcpy(sb->str+sb->len, str, str_len);
        sb->len += str_len;
    }

    return str_succ;
}

int sb_push_cstr_sz(sb *sb, const char *str, size_t size){
    assert(sb != NULL && str != NULL && size > 0);

    assert(sb->str != NULL && sb->cap > 0);

    if(sb->cap > sb->len + size){
        memcpy(sb->str+sb->len, str, size);
        sb->len += size;
    }else{
        size_t temp_cap = sb->cap;

        while(temp_cap <= sb->len + size){
            temp_cap *= 2;
        }

        char * temp  = realloc(sb->str, temp_cap);

        if(temp == NULL){
            fprintf(stderr, "Erorr, Realocation Failed\n");
            return str_fail;
        }

        sb->cap = temp_cap;
        sb->str = temp;
        memcpy(sb->str+sb->len, str, size);
        sb->len += size;
    }

    return str_succ;
}

int sb_push_char(sb *sb, char ch){
    if(sb->cap > sb->len + 1){
        sb->str[sb->len] = ch;
        sb->len++;
    }else{
        size_t temp_cap = sb->cap * 2;
        char * temp  = realloc(sb->str, temp_cap);
        if(temp == NULL){
            fprintf(stderr, "Erorr, Realocation Failed\n");
            return str_fail;
        }
        sb->str = temp;
        sb->str[sb->len] = ch;
        sb->len++;
        sb->cap = temp_cap;
    }
    return str_succ;
}

char * cstr_from_sb(const sb *sb){
    assert(sb != NULL && sb->cap > 0);
    sb->str[sb->len] = 0;
    return sb->str;
}

bool sb_equal(string_buffer sb1, string_buffer sb2){
    assert(sb1.str != NULL && sb2.str != NULL);
    if(sb1.len != sb2.len) return false;
    for(size_t i = 0; i < sb1.len; i++){
        if(sb1.str[i] != sb2.str[i]) return false;
    }
    return true;
}

i64 sb_find_char(string_buffer sb, char c){
    return sv_find_char(*(string_view*)&sb, c);
}

i64 sb_index_of(string_buffer sb, char * s){
    return sv_index_of(*(string_view*)&sb, s);
}

int sb_freadln(sb *sb, FILE *stream){
    assert(stream != NULL && sb != NULL);
    assert(sb->cap > 0 && sb->str != NULL);
    int count = 0;
    int ch = 0;
    while((ch = fgetc(stream)) != EOF && ch != '\n'){
        sb_push_char(sb, ch);
        count++;
    }
    return count;
}

int sb_fread_all(sb *sb, FILE *stream){
    assert(stream != NULL && sb != NULL);
    assert(sb->cap > 0 && sb->str != NULL);
    int count = 0;
    int ch = 0;
    while((ch = fgetc(stream)) != EOF){
        if(stream == stdin && ch == '\n') break;
        sb_push_char(sb, ch);
        count++;
    }
    return count;
}

void sb_println(string_buffer sb){
    if(sb.str == NULL){
        // write(1, "empty\n", 6);
        fwrite("EMPTY_STRING_BUFFER", 1, 20, stdout);
        return;
    }
    fwrite(sb.str, 1, sb.len,stdout);
    fwrite("\n", 1, 1,stdout);
}

void sb_print(string_buffer sb){
    if(sb.str == NULL || sb.len == 0){
        // write(1, "empty", 5);
        fwrite("EMPTY_STRING_BUFFER", 1, 19, stdout);
        return;
    }
    // write(1, s->str, s->len);
    fwrite(sb.str, 1, sb.len,stdout);
}

int sb_fprint(string_buffer sb, FILE *stream){
    if(sb.str == NULL || sb.len == 0){
        return -1;
    }
    fwrite(sb.str, 1, sb.len,stream);
    return sb.len;
}

void sb_fwrite(string_buffer sb, FILE *stream){
    if(sb.str == NULL || sb.len == 0) return;
    fwrite(sb.str, 1, sb.len,stream);
}

void sb_clear(sb *sb){
    assert(sb->str != NULL && sb->cap > 0);
    sb->len = 0;
}

void sb_free(sb *sb){
    assert(sb != NULL);
    free(sb->str);
    sb->str = NULL;
    sb->cap = 0;
    sb->len = 0;
}

