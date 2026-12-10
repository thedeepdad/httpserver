#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#include <stddef.h>
#include "./request_line.h"
#include "../headers/headers.h"

typedef struct {
    HttpRequestLine *request_line;
    HeaderTable *table;

    char *body;
    size_t body_size;
} HttpRequest; 

const HttpRequest* parser_http_request(const char* buffer);

#endif