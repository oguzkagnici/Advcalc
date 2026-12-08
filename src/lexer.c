#include "lexer.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static const char *const FUNCTION_NAMES[] = {"xor", "ls", "rs", "lr", "rr"};
static const size_t FUNCTION_NAME_COUNT = sizeof FUNCTION_NAMES / sizeof *FUNCTION_NAMES;

static int is_function_name(const char *name) {
    for (size_t i = 0; i < FUNCTION_NAME_COUNT; i++) {
        if (strcmp(name, FUNCTION_NAMES[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void lexer_init(Lexer *lexer, const char *source) {
    lexer->cursor = source;
}

static void skip_whitespace(Lexer *lexer) {
    while (isspace((unsigned char)*lexer->cursor)) {
        lexer->cursor++;
    }
}

static Token scan_number(Lexer *lexer) {
    Token token = {0};
    char *end;

    token.type = TOKEN_NUMBER;
    token.number = strtoll(lexer->cursor, &end, 0);
    lexer->cursor = end;
    return token;
}

static Token scan_word(Lexer *lexer) {
    Token token = {0};
    size_t length = 0;

    while (isalpha((unsigned char)lexer->cursor[length])) {
        length++;
    }

    size_t copied = length < TOKEN_TEXT_CAPACITY - 1 ? length : TOKEN_TEXT_CAPACITY - 1;
    memcpy(token.text, lexer->cursor, copied);
    token.text[copied] = '\0';
    lexer->cursor += length;

    if (is_function_name(token.text)) {
        token.type = TOKEN_FUNCTION;
    } else if (strcmp(token.text, "not") == 0) {
        token.type = TOKEN_NOT;
    } else {
        token.type = TOKEN_IDENTIFIER;
    }
    return token;
}

static Token scan_symbol(Lexer *lexer) {
    Token token = {0};

    switch (*lexer->cursor) {
        case '+': token.type = TOKEN_PLUS; break;
        case '-': token.type = TOKEN_MINUS; break;
        case '*': token.type = TOKEN_STAR; break;
        case '&': token.type = TOKEN_AMPERSAND; break;
        case '|': token.type = TOKEN_PIPE; break;
        case '(': token.type = TOKEN_LPAREN; break;
        case ')': token.type = TOKEN_RPAREN; break;
        case ',': token.type = TOKEN_COMMA; break;
        default: token.type = TOKEN_INVALID; break;
    }
    lexer->cursor++;
    return token;
}

Token lexer_next(Lexer *lexer) {
    skip_whitespace(lexer);

    char current = *lexer->cursor;
    if (current == '\0') {
        Token token = {0};
        token.type = TOKEN_EOF;
        return token;
    }
    if (isdigit((unsigned char)current)) {
        return scan_number(lexer);
    }
    if (isalpha((unsigned char)current)) {
        return scan_word(lexer);
    }
    return scan_symbol(lexer);
}
