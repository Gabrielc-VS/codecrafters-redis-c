#include "commands.h"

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
	char* characters = NULL;
	int bulk_size = asprintf(&characters, "$%i\r\n%s\r\n", (int)input.size, input.characters);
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