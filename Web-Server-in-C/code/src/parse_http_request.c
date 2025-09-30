//THIS IS SPARTA
#include <stdio.h>      
#include <string.h>    
#include <stddef.h>     
#include<stdlib.h> 
#include "parse_http_request.h"
void  parse_request_line(char *buffer,http_parse *req)
{
int i=0;
int j=0;
while(buffer[i]!=' ' && buffer[i]!='\0')
{
    req->method[j]=buffer[i];
    i++;
    j++;
}
req->method[j]='\0';
i++;
j=0;
while(buffer[i]!=' ' &&buffer[i]!='\0')
{
    req->full_path[j]=buffer[i];
    i++;
    j++;
}
req->full_path[j]='\0';
i=0;
j=0;
int slash_counter=0;
while(req->full_path[i]!='\0')
{
    if(slash_counter==2)
    {
        req->route[++j]='\0';
        break;
    }
    if(req->full_path[i]=='/')
    {
        slash_counter++;
    }
    req->route[j]=req->full_path[i];
    i++;
    j++;
    
}
j=0;
while(req->full_path[i]!='\0')
{
    req->resource[j++]=req->full_path[i++];

}
req->resource[j]='\0';
}
void parse_headers(char *buffer,http_parse *req)
{
    
    char temp[200];
    strncpy(temp,buffer,sizeof(temp)-1);
    temp[sizeof(temp)-1]='\0';
    char *line=strtok(temp,"\r\n");
    while(line!=NULL)
    {  
        if(strncmp(line,"User-Agent:",11)==0)
        {   
            strncpy(req->useragent,line+12,sizeof(req->useragent)-1);
            req->useragent[sizeof(req->useragent)-1]='\0';
        }
        line=strtok(NULL,"\r\n");
    }
}
void parse_post_content_length(char *buffer,http_parse *req)
{
    char temp[2000];
    char str_content_len[32];
    strcpy(temp,buffer);
    char *line=strtok(temp,"\r\n");
    while(line!=NULL)
    {
        if(strncmp(line,"Content-Length:",15)==0)
        {
            strncpy(str_content_len,line+16,sizeof(str_content_len)-1);
            req->content_length=atoi(str_content_len);
           
            
            break;
        }
     line= strtok(NULL,"\r\n");
    }
}
void parse_post_content(char *buffer,http_parse *req)
{
    printf("the buffer received is %s",buffer);
    printf("content length given is %d",req->content_length);
   char *body=strstr(buffer,"\r\n\r\n");
   body+=4;
   req->content=malloc(req->content_length+1);
   strncpy(req->content,body,req->content_length);
   printf("the real content in %s",req->content);
   req->content[req->content_length]='\0';
}