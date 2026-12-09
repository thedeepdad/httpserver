#ifndef HEADERS_H
#define HEADERS_H
#include <stddef.h>

typedef struct HeaderValue {
    char *value;
    struct HeaderValue *next;
} HeaderValue;

typedef struct HeaderEntry {
    const char *key;
    HeaderValue *value_e;

    struct HeaderEntry *next;
}HeaderEntry;

typedef struct {
    HeaderEntry **buckets;

    size_t capacity;
    size_t size;
} HeaderTable;

int header_table_init(HeaderTable *table, size_t capacity);
int header_table_insert(HeaderTable *table, const char *key, const char *value);
const HeaderValue* header_table_get(const HeaderTable *table, const char *key);
int header_table_remove(HeaderTable *table, const char *key);

#endif