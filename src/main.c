#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <assert.h>
#include <ctype.h>

#include "commands.h"

#define BUF_SIZE 1024

int main() {
	// Disable output buffering

	// char* test_string = "*3\r\n$3\r\nSET\r\n$10\r\nstrawberry\r\n$5\r\ngrape\r\n";
	// RESP_array* array = malloc(sizeof(RESP_array));
	// size_t pos = 0;
	// if(!RESP_parser(test_string, &pos, array)){
	// 	printf("Parser Failure\n");
	// 	free(array);
	// 	return 0;
	// }

	// RESP_SET(0, array);
	// free(array);

	// array = malloc(sizeof(array));
	// pos = 0;
	// test_string = "*2\r\n$3\r\nGET\r\n$10\r\nstrawberry\r\n";
	// RESP_parser(test_string, &pos, array);
	// RESP_GET(0, array);
	// return 0;


	// return 0;
	setbuf(stdout, NULL);
	setbuf(stderr, NULL);
	
	// You can use print statements as follows for debugging, they'll be visible when running tests.
	printf("Logs from your program will appear here!\n");

	int server_fd;
	
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd == -1) {
		fprintf(stderr, "Socket creation failed: %s...\n", strerror(errno));
		return 1;
	}
	
	// Since the tester restarts your program quite often, setting SO_REUSEADDR
	// ensures that we don't run into 'Address already in use' errors
	int reuse = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
		fprintf(stderr, "SO_REUSEADDR failed: %s \n", strerror(errno));
		return 1;
	}
	
	struct sockaddr_in serv_addr = { .sin_family = AF_INET ,
									 .sin_port = htons(6379),
									 .sin_addr = { htonl(INADDR_ANY) },
									};
	
	if (bind(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) != 0) {
		fprintf(stderr, "Bind failed: %s \n", strerror(errno));
		return 1;
	}
	
	int connection_backlog = 5;
	if (listen(server_fd, connection_backlog) != 0) {
		fprintf(stderr, "Listen failed: %s \n", strerror(errno));
		return 1;
	}
	
	while(1){
		struct sockaddr_in client_addr;
		int client_addr_len = sizeof(client_addr);
		printf("Waiting for a client to connect...\n");
	
		int client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
		assert(client_fd != -1);
		printf("Client connected\n");

		pid_t pid = fork();
		if(pid == 0){
			assert(close(server_fd) == 0);
			char* buffer = malloc(BUF_SIZE);

			ssize_t bytes_read;
			while((bytes_read = recv(client_fd, buffer, BUF_SIZE, 0)) != 0){
				printf("BUFFER: %s\n", buffer);
				RESP_array* array = malloc(sizeof(RESP_array));
				size_t pos = 0;
				if(!RESP_parser(buffer, &pos, array)){
					printf("Parser Failure\n");
					free(array);
					free(buffer);
					return 0;
				}
				if(array->elements[0].type == TYPE_STRING){
					char* command = string_toupper(array->elements[0].val.sval->characters);
					if(strcmp(command, "ECHO") == 0){
						printf("ECHO\n");
						RESP_ECHO(client_fd, array);
					} else if(strcmp(command, "PING") == 0){
						printf("PING\n");
						RESP_PING(client_fd);
					} else if(strcmp(command, "SET") == 0){
						printf("SET\n");
						RESP_SET(client_fd, array);
					} else if(strcmp(command, "GET") == 0){
						printf("GET\n");
						RESP_GET(client_fd, array);
					}
				}

				RESP_array_cleanup(array);
				free(buffer);

			}
			printf("Closing connection\n");
		}
		
	}

	close(server_fd);
	return 0;
}
