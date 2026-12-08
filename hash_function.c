#include <stdint.h>

uint64_t hash_function(const char *key) {
    unsigned long hash = 5381;
    int c;
    
    while ((c = *key++)) {
        hash = hash * 33 + c;
    }
    return hash;
}