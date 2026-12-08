#ifndef ADVCALC_LEXER_H
#define ADVCALC_LEXER_H

#include "token.h"

typedef struct {
    const char *cursor;
} Lexer;

void lexer_init(Lexer *lexer, const char *source);
Token lexer_next(Lexer *lexer);

#endif
