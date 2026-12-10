#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../core.h"
#include "headers.h"

int header_table_init(HeaderTable *table, size_t capacity) {

    if (table == NULL || capacity == 0) return -1;

    table->buckets = calloc(capacity, sizeof(HeaderEntry *));

    if (table->buckets == NULL) return -1;
   
    table->capacity = capacity;
    table->size = 0;
    
    return 0;
}

int header_table_insert(HeaderTable *table, const char *key, const char *value) {

    if (table == NULL || key == NULL || value == NULL || table->buckets == NULL || table->capacity == 0) return -1;

    size_t index = hash_function(key) % table->capacity;

    HeaderEntry *entry = table->buckets[index];

    while(entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            break;
        }
        entry = entry->next;
    }

    HeaderValue *node_v = malloc(sizeof(HeaderValue));

    if (node_v == NULL) return -1;

    node_v->value = strdup(value);

    if (node_v->value == NULL) {free(node_v); return -1;}

    node_v->next = NULL;

    if (entry != NULL) {
        HeaderValue **current = &entry->value_e;

        while(*current != NULL) {
            current = &(*current)->next;
        }
        *current = node_v;

        return 0;
    }

    HeaderEntry *node_e = malloc(sizeof(HeaderEntry));

    if (node_e == NULL) {
        free(node_e->value_e);
        free(node_v);
        return -1;
    }

    node_e->key = strdup(key);

    if (node_e->key == NULL) {
        free(node_e->value_e);
        free(node_v);
        free(node_e);
        return -1;
    }

    node_e->value_e = node_v;

    node_e->next = table->buckets[index];
    table->buckets[index] = node_e;
    table->size++;
    
    return 0;
}

const HeaderValue* header_table_get(const HeaderTable* table, const char* key) {

    if (table == NULL || key == NULL || table->buckets == NULL || table->capacity == 0) {return NULL;}
    
    size_t index = hash_function(key) % table->capacity;

    HeaderEntry *entry = table->buckets[index];

    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            break;
        } 
        entry = entry->next;
    }

    if (entry != NULL) {
        HeaderValue *value = entry->value_e;
    
        while (value != NULL) {
            printf("%s\n", value->value);
            value = value->next;
        }
    }
    
    return NULL;
}