#include "token.h"

int token_starts_value(TokenType type) {
    return type == TOKEN_NUMBER || type == TOKEN_IDENTIFIER || type == TOKEN_LPAREN;
}

int token_starts_operand(TokenType type) {
    return token_starts_value(type) || type == TOKEN_FUNCTION || type == TOKEN_NOT;
}
