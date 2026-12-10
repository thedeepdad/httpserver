#include <string.h>
#include "http_utils.h"

const char* find_crlf(const char* buffer) {

    if (buffer == NULL) return NULL;
    
    const char *ptr = buffer;
    
    while (*ptr != '\0') {
        if (ptr[0] == '\r' && ptr[1] == '\n') {
             return ptr;
        }
        ptr++;
    }

    return NULL;
}

const char* find_headers_end(const char* buffer) {

    if(buffer == NULL) return NULL;
    
    const char* b = strstr(buffer, "\r\n\r\n");
    
    return b;
}