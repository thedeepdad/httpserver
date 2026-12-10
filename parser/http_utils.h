#ifndef HTTP_UTILS_H
#define HTTP_UTILS_H

const char* find_crlf(const char* buffer);
const char* find_headers_end(const char* buffer);

#endif