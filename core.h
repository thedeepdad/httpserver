#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#define PORT 8080
#define BACKLOG 10

#include <stdint.h>

uint64_t hash_function(const char *key);

#endif
