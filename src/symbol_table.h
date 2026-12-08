#ifndef ADVCALC_SYMBOL_TABLE_H
#define ADVCALC_SYMBOL_TABLE_H

#define SYMBOL_TABLE_CAPACITY 128

typedef struct {
    char *names[SYMBOL_TABLE_CAPACITY];
    long long values[SYMBOL_TABLE_CAPACITY];
    int count;
} SymbolTable;

void symbol_table_init(SymbolTable *table);
void symbol_table_free(SymbolTable *table);

/* Returns the stored value, or 0 when the variable is not defined. */
long long symbol_table_get(const SymbolTable *table, const char *name);

/* Creates the variable or updates it when it already exists. */
void symbol_table_set(SymbolTable *table, const char *name, long long value);

#endif
