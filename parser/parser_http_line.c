#include <stdlib.h>
#include <string.h>
#include "request_line.h"
#include "http_utils.h"

const HttpRequestLine* parser_request_line(const char* buffer) {

    if (buffer == NULL) return NULL;
    
    const char* end = find_crlf(buffer);

    if (end == NULL) return NULL;

    size_t length = end - buffer;

    char* line = malloc(length + 1);

    if (line == NULL) return NULL;
    
    memcpy(line, buffer, length);
    line[length] = '\0';

    char* method = strtok(line, " ");
    char* target = strtok(NULL, " ");
    char* version = strtok(NULL, " ");

    if (method == NULL || target == NULL || version == NULL || strtok(NULL, " ") != NULL) {
        free(line);
        return NULL;
    }

    HttpRequestLine *request_line = malloc(sizeof(HttpRequestLine));

    if (request_line == NULL) {
        free(line);
        return NULL;
    }

    request_line->method = strdup(method);
    request_line->request_target = strdup(target);
    request_line->http_version = strdup(version);
    
    free(line);

    return request_line;
}