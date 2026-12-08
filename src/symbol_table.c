#include "symbol_table.h"

#include <stdlib.h>
#include <string.h>

static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void symbol_table_init(SymbolTable *table) {
    table->count = 0;
    for (int i = 0; i < SYMBOL_TABLE_CAPACITY; i++) {
        table->names[i] = NULL;
        table->values[i] = 0;
    }
}

void symbol_table_free(SymbolTable *table) {
    for (int i = 0; i < table->count; i++) {
        free(table->names[i]);
        table->names[i] = NULL;
    }
    table->count = 0;
}

static int find_index(const SymbolTable *table, const char *name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

long long symbol_table_get(const SymbolTable *table, const char *name) {
    int index = find_index(table, name);
    return index < 0 ? 0 : table->values[index];
}

void symbol_table_set(SymbolTable *table, const char *name, long long value) {
    int index = find_index(table, name);
    if (index >= 0) {
        table->values[index] = value;
        return;
    }
    if (table->count == SYMBOL_TABLE_CAPACITY) {
        return;
    }
    table->names[table->count] = copy_string(name);
    table->values[table->count] = value;
    table->count++;
}
