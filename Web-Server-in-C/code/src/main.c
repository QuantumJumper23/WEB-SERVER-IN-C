#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdbool.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "parse_http_request.h"
#include "http_handler.h"
#include "utilfunction.h"

void *handle_client(void *arg)
{
	struct client_info *info = (struct client_info *)arg;
	int client_fd = info->client_fd;
	char directory[250];
	strcpy(directory, info->directory);
	printf("the directory us %s",directory);
	char buffer[5000];
	int status;
	status = read(client_fd, buffer, sizeof(buffer));
    
	http_parse request;
	parse_request_line(buffer, &request);
	parse_post_content_length(buffer,&request);
	parse_post_content(buffer,&request);
	
	

	parse_headers(buffer, &request);
	
	
	printf("_%s_\n", request.method);
	printf("_%s_\n", request.route);
	printf("_%s_\n", request.resource);
	printf("%s", request.useragent);
	printf("\nthe full path is %s\n",request.full_path);
	if (status < 0)
		printf("no status");

	if (strcmp(request.method, "GET") == 0)
	{

		if (strcmp(request.route, "/") == 0)
		{
			GET_RESPOND(client_fd);
		}

		else if (strcmp(request.route, "/echo/") == 0)
		{

			GET_ECHO(client_fd, request.resource);
		}
		else if (strcmp(request.route, "/user-agent") == 0)
		{

			GET_USER_AGENT(client_fd, request.useragent);
		}
		else if (strcmp(request.route, "/files/") == 0)
		{
			printf("the directory is %s\n", directory);
			GET_FILES(client_fd, buffer, request.resource, directory);
		}
	}
	else if (strcmp(request.method, "POST") == 0)
	{
		if (strcmp(request.route, "/files/") == 0)
		{
			POST_FILES(client_fd, buffer, directory,request.content_length,request.resource,request.content);
		}
	}
	close(client_fd);
	free(info);
}

int main(int argc, char **argv)
{
	setbuf(stdout, NULL);
	setbuf(stderr, NULL);
	char directory_path[250];
	strcpy(directory_path, ".");
	for (int i = 1; i < argc - 1; i++)
	{
		if (strcmp(argv[i], "--directory") == 0)
		{
			strcpy(directory_path, argv[i + 1]);
		}
	}
	int server_fd, client_addr_len;
	struct sockaddr_in client_addr;
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd == -1)
	{
		printf("Socket creation failed: %s...\n", strerror(errno));
		return 1;
	}

	// Since the tester restarts your program quite often, setting SO_REUSEADDR
	// ensures that we don't run into 'Address already in use' errors
	int reuse = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0)
	{
		printf("SO_REUSEADDR failed: %s \n", strerror(errno));
		return 1;
	}

	struct sockaddr_in serv_addr = {
		.sin_family = AF_INET,
		.sin_port = htons(4221),
		.sin_addr = {htonl(INADDR_ANY)},
	};

	if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) != 0)
	{
		printf("Bind failed: %s \n", strerror(errno));
		return 1;
	}

	int connection_backlog = 5;
	if (listen(server_fd, connection_backlog) != 0)
	{
		printf("Listen failed: %s \n", strerror(errno));
		return 1;
	}

	printf("Waiting for a client to connect...\n");
	client_addr_len = sizeof(client_addr);

	while (true)
	{

		struct client_info *info = malloc(sizeof(struct client_info));
		info->client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
		strcpy(info->directory, directory_path);
		printf("Client connected\n");
		pthread_t tid;
		pthread_create(&tid, NULL, handle_client, info);
	}
	return 0;
}
