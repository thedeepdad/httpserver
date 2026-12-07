#ifndef HEADERS_H
#define HEADERS_H
#include <stddef.h>

typedef struct HeaderValue{
    char *value;
    struct HeaderValue *next;
} HeaderValue;

typedef struct HeaderEntry {
    char *key;
    HeaderValue *values;

    struct HeaderEntry *next;
}HeaderEntry;

typedef struct {
    HeaderEntry **buckets;

    size_t capacity;
    size_t size;
} HeaderTable;

int header_table_init(HeaderTable *table, size_t capacity);

#endif