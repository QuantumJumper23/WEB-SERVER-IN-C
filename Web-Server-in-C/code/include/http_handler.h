void GET_RESPOND(int client_fd);
void GET_ECHO(int client_fd,char *buffer);
void GET_USER_AGENT(int client_fd,char *buffer);
void GET_FILES(int client_fd,char *buffer,char *file_name,char *directory);
void POST_FILES(int client_fd,char *buffer,char *directory,int content_length,char *file_name,char *content);
void HTTP_ERROR(int client_fd);