#ifndef ADVCALC_TOKEN_H
#define ADVCALC_TOKEN_H

#define TOKEN_TEXT_CAPACITY 64

typedef enum {
    TOKEN_EOF,
    TOKEN_NUMBER,
    TOKEN_IDENTIFIER,
    TOKEN_FUNCTION,
    TOKEN_NOT,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_AMPERSAND,
    TOKEN_PIPE,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_COMMA,
    TOKEN_INVALID
} TokenType;

typedef struct {
    TokenType type;
    long long number;
    char text[TOKEN_TEXT_CAPACITY];
} Token;

/* A value is a constant, a variable or a parenthesised expression. */
int token_starts_value(TokenType type);

/* An operand is a value or a prefix operator, i.e. anything that may
   legally follow a binary operator. */
int token_starts_operand(TokenType type);

#endif
