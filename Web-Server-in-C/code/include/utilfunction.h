struct client_info{
    int client_fd;
    char directory[100];
};
int get_text_length(const char *buffer);
char* get_text(const char *buffer);