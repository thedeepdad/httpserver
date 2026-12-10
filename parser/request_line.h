#ifndef REQUEST_LINE_H
#define REQUEST_LINE_H
#include <stddef.h>

typedef struct {
    const char *method;
    const char *request_target;
    const char *http_version;
} HttpRequestLine;

const HttpRequestLine* parser_request_line(const char* buffer);

#endif