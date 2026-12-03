#ifndef COMMANDS_H
#define COMMANDS_H

#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include "parser.h"

#define NULL_BULK_STRING "$-1\r\n"

typedef struct {
    char* key;
    char* value;
} key_value;

extern key_value* g_key_value;

char* string_toupper(char* input);
char* append_str(char* dest, const char* src);\
string get_bulk_string(string input);

void RESP_PING(int client_fd);
void RESP_ECHO(int client_fd, RESP_array* array);
void RESP_SET(int client_fd, RESP_array* array);
void RESP_GET(int client_fd, RESP_array* array);

#endif /* COMMANDS_H */