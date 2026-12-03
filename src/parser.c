#include "parser.h"

bool RESP_parser(char* input, size_t* pos, RESP_array* out){
    int size = (int)(input[++*pos] - '0'); //skip * and then get size
    out->elements = malloc(size * sizeof(RESP_array_element));
    out->size = size;
    
    ++*pos;//skip the size
    size_t array_pos = 0;
    while(input[*pos] != '\0' && array_pos < size){
        if(input[*pos] == '\r' || input[*pos] == '\n'){ 
            ++*pos;
            continue;
        }

        switch(input[*pos]){
            case '*':
                RESP_array* nested_array = malloc(sizeof(RESP_array));
                if(!RESP_parser(input, pos, nested_array)){
				    printf("Nested array parser failure\n");
                    return false;
                }
                out->elements[array_pos].type = TYPE_ARRAY;
                out->elements[array_pos].val.nested_array = nested_array;
                array_pos++;

                break;
            case '$':
                string* output_string = malloc(sizeof(string));
                if(!RESP_bulk_string_parser(input, pos, output_string)){
                    printf("Bulk string parser failure\n");
                    return false;
                }

                out->elements[array_pos].type = TYPE_STRING;
                out->elements[array_pos].val.sval = output_string;
                array_pos++;

                break;
            case ':':
                int* output_int = malloc(sizeof(int));
                if(!RESP_int_parser(input, pos, output_int)){
                    printf("Int parser failure\n");
                    return false;
                }

                out->elements[array_pos].type = TYPE_INT;
                out->elements[array_pos].val.ival = output_int;
                array_pos++;

                break;
            default:
                printf("Trouble char: %c\n", input[*pos]);
                return false;
        }
    }

    return true;
}

bool RESP_bulk_string_parser(char* input, size_t* pos, string* out){
    
    int size = (int)(input[++*pos] - '0');

    out->characters = malloc(size+1);
    out->size = size;
    ++*pos; //skip size
    size_t string_pos = 0;
    while(input[*pos] != '\0' && string_pos < size){
        if(input[*pos] == '\r' || input[*pos] == '\n'){ 
            ++(*pos);
            continue;
        }
        
        out->characters[string_pos++] = input[(*pos)++];
    }
    out->characters[string_pos] = '\0';
    return true;
}

bool RESP_int_parser(char* input, size_t* pos, int* out){
    *out = (int)input[++*pos];
    
    return true;
}

bool RESP_bool_parser(char* input, size_t* pos, bool* out){



    return true;
}

void RESP_array_cleanup(RESP_array* array){
    for(int i = 0; i < array->size; i++){
        switch(array->elements[i].type){
            case TYPE_ARRAY:
                RESP_array_cleanup(array->elements[i].val.nested_array);
                break;
            case TYPE_STRING:
                free(array->elements[i].val.sval->characters);
                free(array->elements[i].val.sval);
                break;
            case TYPE_INT:
                free(array->elements[i].val.ival);
                break;
            default:
                printf("Cannot Free an unknown type\n");
                return;
        }
    }

    free(array);
}
