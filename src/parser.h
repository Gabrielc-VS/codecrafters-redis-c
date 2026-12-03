#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef u_int8_t u8;
typedef u_int16_t u16;
typedef u_int32_t u32;
typedef u_int64_t u64;

typedef u8 b8;
typedef u16 b16;
typedef u32 b32;
typedef u64 b64;

#define TRUE 1
#define FALSE 0

typedef struct {
    char* characters;
    size_t size;
} string;

typedef struct RESP_array RESP_array;
typedef struct RESP_array_element RESP_array_element;

struct RESP_array{
    RESP_array_element* elements;
    size_t size;
};

struct RESP_array_element{ //I think using pointers here helps with cleanup
    enum {TYPE_INT, TYPE_STRING, TYPE_ARRAY} type;
    union {
        int* ival;
        string* sval;
        RESP_array* nested_array;
    } val;
};

b8 RESP_string_parser(char* input, size_t* pos, string* out);
b8 RESP_int_parser(char* input, size_t* pos, int* out);

b8 RESP_parser(char* input, size_t* pos, RESP_array* out);
void RESP_array_cleanup(RESP_array* array);

#endif /* PARSER_H */