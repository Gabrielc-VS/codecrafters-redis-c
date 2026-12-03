#ifndef COMMANDS_H
#define COMMANDS_H

#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include "parser.h"

char* string_toupper(char* input);
char* append_str(char* dest, const char* src);\
string get_bulk_string(string input);

void RESP_PING(int client_fd);
void RESP_ECHO(int client_fd, RESP_array* array);

#endif /* COMMANDS_H */