#include "parser.h"

#include <string.h>

static long long parse_or(Parser *parser);
static long long parse_and(Parser *parser);
static long long parse_additive(Parser *parser);
static long long parse_multiplicative(Parser *parser);
static long long parse_factor(Parser *parser);

void parser_init(Parser *parser, const char *expression, const SymbolTable *symbols) {
    lexer_init(&parser->lexer, expression);
    parser->has_lookahead = 0;
    parser->failed = 0;
    parser->symbols = symbols;
}

static Token *peek(Parser *parser) {
    if (!parser->has_lookahead) {
        parser->lookahead = lexer_next(&parser->lexer);
        parser->has_lookahead = 1;
    }
    return &parser->lookahead;
}

static Token take(Parser *parser) {
    Token token = *peek(parser);
    parser->has_lookahead = 0;
    return token;
}

static void fail(Parser *parser) {
    parser->failed = 1;
}

/* After a binary operator the next token has to start an operand. */
static int accept_operand(Parser *parser) {
    if (token_starts_operand(peek(parser)->type)) {
        return 1;
    }
    fail(parser);
    return 0;
}

static long long parse_or(Parser *parser) {
    long long value = parse_and(parser);

    while (!parser->failed && peek(parser)->type == TOKEN_PIPE) {
        take(parser);
        if (!accept_operand(parser)) {
            break;
        }
        value |= parse_and(parser);
    }
    return value;
}

static long long parse_and(Parser *parser) {
    long long value = parse_additive(parser);

    while (!parser->failed && peek(parser)->type == TOKEN_AMPERSAND) {
        take(parser);
        if (!accept_operand(parser)) {
            break;
        }
        value &= parse_additive(parser);
    }
    return value;
}

static long long parse_additive(Parser *parser) {
    long long value = parse_multiplicative(parser);

    while (!parser->failed) {
        TokenType type = peek(parser)->type;
        if (type != TOKEN_PLUS && type != TOKEN_MINUS) {
            break;
        }
        take(parser);
        if (!accept_operand(parser)) {
            break;
        }
        long long operand = parse_multiplicative(parser);
        value = type == TOKEN_PLUS ? value + operand : value - operand;
    }
    return value;
}

static long long parse_multiplicative(Parser *parser) {
    long long value = parse_factor(parser);

    while (!parser->failed && peek(parser)->type == TOKEN_STAR) {
        take(parser);
        if (!accept_operand(parser)) {
            break;
        }
        value *= parse_factor(parser);
    }
    return value;
}

/* Two values written next to each other are not a valid expression. */
static long long reject_adjacent_value(Parser *parser, long long value) {
    if (token_starts_value(peek(parser)->type)) {
        fail(parser);
    }
    return value;
}

static long long parse_function(Parser *parser, const char *name) {
    if (take(parser).type != TOKEN_LPAREN) {
        fail(parser);
        return 0;
    }

    long long left = parse_or(parser);
    if (parser->failed || take(parser).type != TOKEN_COMMA) {
        fail(parser);
        return 0;
    }

    long long right = parse_or(parser);
    if (parser->failed || take(parser).type != TOKEN_RPAREN) {
        fail(parser);
        return 0;
    }

    if (strcmp(name, "xor") == 0) {
        return left ^ right;
    }
    if (strcmp(name, "ls") == 0) {
        return left << right;
    }
    if (strcmp(name, "rs") == 0) {
        return left >> right;
    }
    if (strcmp(name, "lr") == 0) {
        return (long long)(((unsigned long long)left << right) | ((unsigned long long)left >> (64 - right)));
    }
    return (long long)(((unsigned long long)left >> right) | ((unsigned long long)left << (64 - right)));
}

static long long parse_factor(Parser *parser) {
    Token token = take(parser);

    switch (token.type) {
        case TOKEN_NUMBER:
            return reject_adjacent_value(parser, token.number);
        case TOKEN_IDENTIFIER:
            return reject_adjacent_value(parser, symbol_table_get(parser->symbols, token.text));
        case TOKEN_LPAREN: {
            long long value = parse_or(parser);
            if (parser->failed || take(parser).type != TOKEN_RPAREN) {
                fail(parser);
            }
            return value;
        }
        case TOKEN_NOT: {
            if (take(parser).type != TOKEN_LPAREN) {
                fail(parser);
                return 0;
            }
            long long value = parse_or(parser);
            if (parser->failed || take(parser).type != TOKEN_RPAREN) {
                fail(parser);
                return 0;
            }
            return ~value;
        }
        case TOKEN_FUNCTION:
            return parse_function(parser, token.text);
        default:
            fail(parser);
            return 0;
    }
}

int parser_evaluate(Parser *parser, long long *result) {
    long long value = parse_or(parser);

    if (parser->failed || peek(parser)->type != TOKEN_EOF) {
        return 0;
    }
    *result = value;
    return 1;
}
