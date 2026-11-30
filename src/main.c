#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>

//Maybe would like to do EventDispatcher instead of threads for multiple users
void* handleClientConnection(void* args){
	int client_fd = *(int*)args;
	free(args);

	const char* response = "+PONG\r\n";
	char buffer[1024];

	while(1){
		ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
		if(bytes_read < 0) break;
		send(client_fd, response, strlen(response), 0);
	}
}

// int g_server_fd;

int main() {
	// Disable output buffering
	setbuf(stdout, NULL);
	setbuf(stderr, NULL);
	
	// You can use print statements as follows for debugging, they'll be visible when running tests.
	printf("Logs from your program will appear here!\n");

	// Uncomment the code below to pass the first stage
	
	int server_fd, client_addr_len;
	struct sockaddr_in client_addr;
	
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd == -1) {
		printf("Socket creation failed: %s...\n", strerror(errno));
		return 1;
	}
	
	// Since the tester restarts your program quite often, setting SO_REUSEADDR
	// ensures that we don't run into 'Address already in use' errors
	int reuse = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
		printf("SO_REUSEADDR failed: %s \n", strerror(errno));
		return 1;
	}
	
	struct sockaddr_in serv_addr = { .sin_family = AF_INET ,
									 .sin_port = htons(6379),
									 .sin_addr = { htonl(INADDR_ANY) },
									};
	
	if (bind(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) != 0) {
		printf("Bind failed: %s \n", strerror(errno));
		return 1;
	}
	
	int connection_backlog = 5;
	if (listen(server_fd, connection_backlog) != 0) {
		printf("Listen failed: %s \n", strerror(errno));
		return 1;
	}
	
	while(1){
		printf("Waiting for a client to connect...\n");
		client_addr_len = sizeof(client_addr);
	
		int* client_fd = malloc(sizeof(int));
		if(!client_fd){
			perror("Memory alloc failed\n");
			continue;
		}

		*client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
		if(*client_fd == -1){
			printf("Accept Failed: %s \n", strerror(errno));
			free(client_fd);
			continue;
		}
		printf("Client connected\n");

		pthread_t thread;
		if(pthread_create(&thread, NULL, handleClientConnection, client_fd) != 0){
			perror("Thread creation failed");
			close(*client_fd);
			free(client_fd);
			continue;
		}

		pthread_detach(thread);
	}

	close(server_fd);
	return 0;
}
