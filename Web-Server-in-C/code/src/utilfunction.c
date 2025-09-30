#include<stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include<stdbool.h>
#include<pthread.h>
//HERE LIES FUNCTION WHICH I WILL USE FOR STRING MANIPULATION OR DATA EXTRACTION AS C 
// DO NOT HAVE VERY GOOD SUPPORT FOR STRING MANIPULATION LIKE C++ OR JAVA AND MAKE IT 
//LESS CLUTTERED.





int get_text_length(const char *buffer)
{
    char *header=strstr(buffer,"Content-Length:");
    if(header==NULL)
    return -1;
    header=header+strlen("Content-Length:");
    while(*header==' ')
    {
        header++;
    }
    int content_length=atoi(header);
    return content_length;

}
char* get_text(const char *buffer)
{
    char *text_body=strstr(buffer,"\r\n\r\n");
    text_body=text_body+4;
    int length=get_text_length(buffer);
    char *text=malloc(length+1);
    strncpy(text,text_body,length);
    return text;
}