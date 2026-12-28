#ifndef LIB_3MAN
#define LIB_3MAN
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef float f32;
typedef double f64;
#ifdef _WIN32
    #include <BaseTsd.h>
    typedef SSIZE_T ssize_t;
#else
    #include <unistd.h>
#endif
// #define false 0
// #define true 1

// ############ Arena allocator ##############################################
#define KiB(x) ((uint64_t)(x) << 10)
#define MiB(x) ((uint64_t)(x) << 20)
#define GiB(x) ((uint64_t)(x) << 30)

// single arena
typedef struct {
  void *memory;
  void *address;
  size_t capacity;
  size_t cur_size;
} Arena;

// for multiple ArenaList (linked list of Arenas)
typedef struct ArenaList {
  Arena arena;
  struct ArenaList *prev;
  struct ArenaList *next;
} ArenaList;

Arena create_Arena(size_t arena_size);
void *arena_Alloc(Arena *arena, size_t size); // reserves a size inside the arena and returns a pointer to the start of it
void arena_reset(Arena *arena); // resets the arena (!!!data inside the arena can be overwritten)
void arena_free(Arena *arena);

// for multiple Arenas (linked list of Arenas)
ArenaList *create_ArenaList(size_t size);
void *arenaList_Alloc(ArenaList **arenalist, size_t size);// reserves a size inside the arenaList and returns a pointer to the start of it
void *arenaList_Realloc(ArenaList **arenaList, void *p, size_t oldsz , size_t newsz); // TODO REWRITE IT, IT DOESN"T WORK
void arenaList_free(ArenaList * arenaList);
// #########################################################

// ############ Binary TREE ##############################################
// TODO: IMPLIMENT BINARY TREE's FUNCTIONS
typedef struct bt_node {
  i64 value;
  struct bt_node *right;
  struct bt_node *left;
}bt_node;

// ###########################################################################

// ############ Length-Based string and dynamicly allocated string #############
#define FNV32_PRIME 0x01000193
#define FNV32_OFFSET_BASIS 0x811C9DC5

typedef struct {
  char *str;
  size_t len;
} string_view;

typedef struct {
  char *str;
  size_t len;
  size_t cap;
} string_buffer;

typedef string_view sv;
typedef string_buffer sb;

enum { str_fail = -1, str_succ, str_err };

#define sv_from_lit(str) (sv){str, sizeof(str) - 1}

// string-view functions ###############################################
string_view sv_from_cstr_sz(const char *str, size_t size);// creating a string view from char * + size

bool sv_eq_cstr(string_view sv, const char *str);// cheking if char * is the same as the string_view in terms of characters

u32 sv_hash32(string_view sv);

string_view sv_from_cstr(const char *str);// creating a string view from char *

string_view sv_from_sb(const string_buffer *sb);// string view from string buffer (a view to that string buffer)

size_t sb_split_svs_char(const string_buffer * sb, char delimiter, string_view * sv_arr /* can be NULL*/, size_t sv_arr_len /* can be 0*/);// splits sb into sv_arr (use own array), returns the number of sub string (svs) in that sb

bool sv_equal(const string_view *sv1, const string_view *sv2); // compare 2 string-views returns 0 if not equal and 1 if they are equal

i64 sv_find_char(string_view sv, char c);// return the first index of char in the string_view, if not found returns -1

u64 sv_count_char(string_view sv, char ch);// returns the number of times the character is in the sv

i64 sv_index_of(string_view sv, char * s);// returns index of the start of a string could be a string of 1 chracter

bool sv_to_int64(const string_view *sv, i64 *out);// return true (1) if succesful else false (0), out is the pointer to which it writes the parsed number

bool sv_to_int32(const string_view *sv, i32 *out);// return true (1) if succesful else false (0), out is the pointer to which it writes the parsed number

bool sv_to_float64(const string_view *sv, f64 *out);// return true (1) if succesful else false (0), out is the pointer to which it writes the parsed number 

bool sv_starts_with(string_view sv, const char * str);

bool sv_ends_with(string_view sv, const char * str);

void sv_println(string_view sv); // prints string-view's string with new line(\n) at the end of it

void sv_print(string_view sv); // prints the sdtring-view's string

void sv_fwrite(string_view sv, FILE *file); // wirtes sdtring-view to a file stream 
// string_buffer functions ###########################################################string_buffer create_sb_empty(size_t cap);

string_buffer create_sb_empty(size_t cap);

string_buffer sb_from_cstr(const char *str);// creating a string-buffer from char *

string_buffer create_sb_inside_arenaList(ArenaList **arenaList, size_t cap);

string_buffer sb_arenaList_from_cstr_sz(ArenaList **arenaList, const char *str, size_t size); // creating a string-buffer from char * with it's size inside an areanaList

int sb_arenaList_push_cstr_sz(ArenaList **arenaList, string_buffer *sb, const char *str, size_t size);

int sb_arenaList_push_sv(ArenaList **arenaList, string_buffer *sb, string_view sv);

int sb_cat(string_buffer *dest, string_buffer *src); // concatanate two string-buffers in the heap

string_buffer sb_from_sv(const string_view *sv); // creates a string-buffer from a string view in the heap

int sb_push_sv(string_buffer *sb, const string_view *sv); // append (push) a string-view inside a string-buffer

int sb_push_cstr(string_buffer *sb, const char *str);// append (push) a char * inside a string-buffer

int sb_push_cstr_sz(string_buffer *sb, const char *str, size_t size);// append (push) a char * (with its size) inside a string-buffer

int sb_push_char(string_buffer *sb, char ch);// append (push) a charachter inside a string-buffer

char * cstr_from_sb(const string_buffer *sb);// char * with /0 at the end from string_buffer

bool sb_equal(string_buffer sb1, string_buffer sb2); // compare 2 string_buffers returns 1 (true) they are equals, else returns 0 (false)

i64 sb_find_char(string_buffer sb, char c);

int sb_freadln(string_buffer *sb, FILE *stream);// reads a line from a file stream

int sb_fread_all(string_buffer *sb, FILE *stream);// reads everything from a file stream (stops at EOF)

void sb_println(string_buffer sb); // prints a string-buffer's string (current used bytes (chars)) with new line(\n) at the end

void sb_print(string_buffer sb); // prints a string-buffer's string

int sb_fprint(string_buffer sb, FILE *stream);// prints sb to file stream, it returns len else -1

void sb_fwrite(string_buffer sb, FILE *stream);// wirtes sb to a file stream

void sb_clear(sb *sb);// Resets string_buffer's length (len) to zero (0)

void sb_free(string_buffer *sb); // frees string-buffer (for the heap one not the arena one)
// ###########################################################################################

//############ Utility #######################################################################

typedef struct{
  u8 * buf;
  size_t size;
  size_t offset;
} Buffer;

u32 u32_entropy_random(void);//os based unsigned 32bit integer pseudo-random entropy generator

f64 f64_random_range(f64 min, f64 max);// return float 64bit (double) based on a range [min, max]

f32 f32_random_range(f32 min, f32 max);// return float 32bit (float) based on a range [min, max]

u32 u32_random_range(u32 min, u32 max);// return unsigned integer 32bit based on a range [min, max]

u16 u16_bswap(u16 x);//swaping bits (Endianess) 16bit

u32 u32_bswap(u32 x);//swaping bits (Endianess) 32bit

u64 u64_bswap(u64 x);//swaping bits (Endianess) 64bit

Buffer buffer_read_file(const char * file);// reads an entier file into a Buffer

void * buffer_get_next_sz(Buffer * buffer, size_t size);// it uses a cursor like into that buffer and moves it by the size, it returns the ptr before that.

sv buffer_get_next_sv(Buffer * buffer, size_t len);

sv buffer_get_next_sv_by_char(Buffer * buffer, char ch);

void buffer_move_cursor(Buffer * buffer, size_t size);

void buffer_reset(Buffer * buffer);// reset the cursor of the Buffer or the offset.

size_t buffer_write_file(Buffer buffer, const char * file_name);// write the entier Buffer into a file

void buffer_free(Buffer *buffer);// frees the Buffer's memory and rests it.

f64 min_f64(f64 a, f64 b);

f32 min_f32(f32 a, f32 b);

u64 min_u64(u64 a, u64 b);

u32 min_u32(u32 a, u32 b);

i64 min_i64(i64 a, i64 b);

i32 min_i32(i32 a, i32 b);

f64 max_f64(f64 a, f64 b);

f32 max_f32(f32 a, f32 b);

u64 max_u64(u64 a, u64 b);

u32 max_u32(u32 a, u32 b);

i64 max_i64(i64 a, i64 b);

i32 max_i32(i32 a, i32 b);
// ###########################################################################################

// ########### C3SV ##########################################################################

typedef enum { string_ = 1, float64_, int64_, boolean_ } csv_type;

typedef struct {
  string_view *head;
  csv_type *types;
  void **data; // maybe void * is better for infering the types later
  size_t numrows;
  size_t numcols;
  ArenaList *gl_arena;
} CSV;

CSV *create_csv(void); // creates an empty csv struct in memory

CSV *load_csv(char *file_name);// load with types (only int and float 64bit)

void csv_free(CSV *csv); // free csv in memory

void csv_print_head(const CSV *csv);// prints head

void csv_print_row(const void *row, csv_type * row_types, size_t numcolumns);

void csv_print_types(const CSV *csv);

void csv_print_column_from_string(const CSV *csv, string_view column_name);

void csv_write_file(const char *filename, const CSV *csv); // write a csv file 

ssize_t csv_get_column_index(const CSV *csv, string_view name); // returns -1 if it doesn't find the column name

i32 csv_write_json(const CSV *csv, const char *filename);// writes a json files from a csv in memory

i64 csv_get_int_by_name(const CSV *csv, size_t row, string_view col_name);

f64 csv_get_float_by_name(const CSV *csv,size_t row, string_view col_name);

string_view csv_get_sv_by_name(const CSV *csv, size_t row, string_view col_name);

int64_t csv_column_sum_int(const CSV* csv, size_t col_index);

f64 csv_column_sum_float(const CSV* csv, size_t col_index);

f64 csv_column_mean(const CSV* csv, size_t col_index);

f64 csv_column_min(const CSV* csv, size_t col_index);

f64 csv_column_max(const CSV* csv, size_t col_index);

size_t csv_row_count(const CSV *csv);

size_t csv_column_count(const CSV *csv);

string_view csv_column_name(const CSV* csv, size_t column);

void print_type(csv_type t);
// ##########################################################################################

//############ Matrix #######################################################################
typedef struct {
    f64    *mtx;
    size_t rows;
    size_t cols;
}Matrix;

// TODO : I NEED TO FINISH THESE MATRIX FUNCTIONS
Matrix matrix_create_empty(size_t rows, size_t cols);// creates a matrix full of zeros

Matrix matrix_create(size_t rows, size_t cols, f64 arr[rows][cols]);// creates a matrix from a 2d array

int matrix_fill(Matrix *matrix, f64 value);// fills the matrix with the value given

void matrix_randomize(Matrix* matrix, f64 min, f64 max);// fills the matrix with random numbers between min and max both includes

void matrix_add(Matrix *a, Matrix b);// addes matrix b to a

void matrix_sub(Matrix *a, Matrix b);// subtructs matrix b from a 

void matrix_mul(Matrix *a, Matrix b);// multiplaying a by b and storing the result in a

Matrix matrix_dot(Matrix a, Matrix b);// returns a matrix which is the result of matrix a multiplied by matrix b

void matrix_scale(Matrix *matrix, f64 k);// multiplies each element in the matrix with the value k

Matrix matrix_copy(Matrix src);// creates a copy of a matrix (must be freed)

void matrix_map(Matrix *matrix, f64(*func)(f64));// does the function func for every elemnt of the matrix

Matrix matrix_transpose(Matrix matrix);// matrix transpose (fliping rows with columns) M[R x C] -> M[C x R]

void matrix_print(Matrix matrix);// prints the matrix

void matrix_free(Matrix *matrix);// free memory

//############ Vector #######################################################################
typedef struct {
    f64    *vec;
    size_t len;
}Vector; 

Vector vector_create_empty(size_t len);// creates a vector full of zeros

Vector vector_create(size_t len, f64 arr[len]);// creates a vector from an array of float-64-bit

void vector_randomize(Vector* vector, f64 min, f64 max);

void vector_scale(Vector *vector, f64 k);

Vector vector_dot(Vector a, Vector b);

void vector_free(Vector *vec);// free memory

// ######################################################################################################################

//############ simple images for now ################################################################################################
typedef struct{
  u32 width;
  u32 height;
  u16 maxval;
  u8 channels;
  void *data;
} PnmIamge;

PnmIamge *image_load_pnm(const char * file);
// ######################################################################################################################

#endif