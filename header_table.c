#include "headers.h"
#include <stdlib.h>

int header_table_init(HeaderTable *table, size_t capacity) {

    if (table == NULL || capacity == 0) return -1;

    table->buckets = calloc(capacity, sizeof(HeaderEntry *));

    if (table->buckets == NULL) return -1;
   
    table->capacity = capacity;
    table->size = 0;
    
    return 0;
}