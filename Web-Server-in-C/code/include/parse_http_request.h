typedef struct{
	int content_length;
	char *content;
	char method[10];//Method -> GET,POST 
	char full_path[200]; //Full_Path->actual resource with info like /ECHO/hello.txt
    char route[30]; //Like ECHO,FILES 
	char resource[200];//Like hello.txt or hi
    char useragent[200];//for user agent cause it have separate line idk why
	
    
}http_parse;
void parse_request_line(char *buffer,http_parse *req);
void parse_headers(char *buffer,http_parse *req);
void parse_post_content_length(char *buffer,http_parse *req);
void parse_post_content(char *buffer,http_parse *req);