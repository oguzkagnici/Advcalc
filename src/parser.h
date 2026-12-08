#ifndef ADVCALC_PARSER_H
#define ADVCALC_PARSER_H

#include "lexer.h"
#include "symbol_table.h"

typedef struct {
    Lexer lexer;
    Token lookahead;
    int has_lookahead;
    int failed;
    const SymbolTable *symbols;
} Parser;

void parser_init(Parser *parser, const char *expression, const SymbolTable *symbols);

/* Parses and evaluates a complete expression. Returns 1 on success and
   stores the result in *result, or returns 0 when the input is invalid. */
int parser_evaluate(Parser *parser, long long *result);

#endif
