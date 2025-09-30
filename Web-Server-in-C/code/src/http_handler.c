#include <stdio.h>
#include <string.h>      
#include <stdlib.h>      
#include <sys/socket.h>  
#include <unistd.h>      
#include "utilfunction.h"
void GET_RESPOND(int client_fd)
{
	char *respond = "HTTP/1.1 200 OK\r\n\r\n";
	send(client_fd, respond, strlen(respond), 0);
}
void GET_ECHO(int client_fd, char *text)
{

	int text_length = strlen(text);
	char respond[1024];
	sprintf(respond, "HTTP/1.1 200 OK\r\n"
					 "Content-Type: text/plain\r\n"
					 "Content-Length: %d\r\n"
					 "\r\n"
					 "%s",
			text_length, text);

	send(client_fd, respond, strlen(respond), 0);
}
void GET_USER_AGENT(int client_fd, char *user_agent)
{
	int len = strlen(user_agent);
	printf("the user agent len is %zu", strlen(user_agent));
	printf("the user agent is %s", user_agent);
	char respond[1024];
	printf("i am in get user agent");
	sprintf(respond, "HTTP/1.1 200 OK\r\n"
					 "Content-Type: text/plain\r\n"
					 "Content-Length: %d\r\n"
					 "\r\n"
					 "%s",
			len, user_agent);
	send(client_fd, respond, strlen(respond), 0);
}
void GET_FILES(int client_fd, char *buffer, char *file_name, char *directory)
{

	char file_path[500];

	snprintf(file_path, sizeof(file_path), "%s/%s", directory, file_name);
	printf("Requested fie : %s\n", file_path);
	FILE *fp = fopen(file_path, "rb");
	if (!fp)
	{
		char *respond = "HTTP/1.1 404 Not Found\r\n\r\n ";
		send(client_fd, respond, strlen(respond), 0);
	}
	else
	{
		fseek(fp, 0, SEEK_END);
		long size = ftell(fp);
		rewind(fp);
		char *file_buf = malloc(size);
		fread(file_buf, 1, size, fp);
		fclose(fp);
		char header[256];
		snprintf(header, sizeof(header), "HTTP/1.1 200 OK\r\n"
										 "Content-Type: application/octet-stream\r\n"
										 "Content-Length: %ld\r\n"
										 "\r\n",
				 size);
		send(client_fd, header, strlen(header), 0);
		send(client_fd, file_buf, size, 0);
		free(file_buf);
	}
}
void POST_FILES(int client_fd, char *buffer, char *directory,int content_len,char *file_name,char *content)
{
	char file_path[200];

	printf("the file name is -> %s\n",file_name);
	snprintf(file_path, sizeof(file_path), "%s/%s", directory, file_name);
	printf("the file path iss-> %s\n",file_path);
	printf("the directory is ->%s\n",directory);
	printf("the content inside is-> %s",content);
	FILE *fp = fopen(file_path, "wb");
	//-------------Putting in file below-------------
	if (fp == NULL)
	{
		char *respond = "HTTP/1.1 505 Internal Server Error\r\n\r\n";
		send(client_fd, respond, strlen(respond), 0);
	}
	else
	{	char text[1000];
		fwrite(content, 1, content_len, fp);
		fclose(fp);

		char respond[200];
		snprintf(respond, sizeof(respond),
				 "HTTP/1.1 201 Created\r\n"
				 "Content-Length: 0\r\n"
				 "\r\n");

		send(client_fd, respond, strlen(respond), 0);
	}
}
void HTTP_ERROR(int client_fd)
{
	char *respond = "HTTP/1.1 404 Not Found\r\n\r\n";
	send(client_fd, respond, strlen(respond), 0);
}