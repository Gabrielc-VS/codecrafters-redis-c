#include "commands.h"
key_value* g_key_value = NULL;

char* string_toupper(char* input){
    int size = strlen(input);

    for(int i = 0; i < size; i++){
        input[i] = toupper(input[i]);
    }

    return input;
}

char* append_str(char* dest, const char* src){
	size_t dest_len = dest ? strlen(dest) : 0;
	size_t src_len = strlen(src);

	char* temp = realloc(dest, dest_len + src_len + 1);
	if(!temp){
		free(dest);
		return NULL;
	}

	dest = temp;
	memcpy(dest+dest_len, src, src_len+1);
	return dest;
}

string get_bulk_string(string input){
	if(input.characters == NULL){
		string output = {.characters = NULL_BULK_STRING, .size = sizeof(NULL_BULK_STRING)};
		return output;
	}
	char* characters = NULL;
	int bulk_size = asprintf(&characters, "$%i\r\n%.s\r\n", (int)input.size, input.characters);
	string output = { .characters = characters, .size = bulk_size};
	return output;
}

void RESP_PING(int client_fd){
	const char* response = "+PONG\r\n";
	send(client_fd, response, strlen(response), 0);
}

void RESP_ECHO(int client_fd, RESP_array* array){ //this currently only encodes the strings 
	size_t size = array->size;
	char* message = NULL;

	for(int i = 1; i < size; i++){
		printf("ECHO LOOP\n");
		if(array->elements[i].type){
			string bulk_string = get_bulk_string(*array->elements[i].val.sval);
			if(!(message = append_str(message, bulk_string.characters))){
				printf("Error appending string");
				return;
			}
		}
	}

	send(client_fd, message, strlen(message), 0);
	free(message);
}

void RESP_SET(int client_fd, RESP_array* array){
	if(array->size < 3){
		printf("Unable to set, not enough arguments\n");
		return;
	}
	g_key_value = malloc(sizeof(key_value));

	asprintf(&g_key_value->key, "%s", array->elements[1].val.sval->characters);
	asprintf(&g_key_value->value, "%s", array->elements[2].val.sval->characters);

	const char* response = "+OK\r\n";

	// printf("SET\n");
	// printf("KEY: %s\n", g_key_value->key);
	// printf("VALUE: %s\n", g_key_value->value);

	send(client_fd, response, strlen(response), 0);
}

void RESP_GET(int client_fd, RESP_array* array){
	char* key = array->elements[1].val.sval->characters;
	char* value = NULL;

	if(strcmp(key, g_key_value->key) == 0){
		// printf("TRUE\n");
		value = g_key_value->value;
	}

	// printf("GET\n");
	// printf("KEY: %s\n", key);
	// printf("VALUE: %s\n", value);

	string input = {.characters = value, .size = sizeof(value)};
	string response = get_bulk_string(input);

	printf("response: %s\n", response.characters);

	// strcmp(response.characters, "$5\r\ngrape\r\n") ? printf("TRUE\n") : printf("FALSE\n");

	send(client_fd, response.characters, strlen(response.characters), 0);
}