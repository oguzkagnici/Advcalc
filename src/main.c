#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "symbol_table.h"

#define MAX_LINE_LENGTH 257

static char *trim(char *text) {
    while (isspace((unsigned char)*text)) {
        text++;
    }
    char *end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return text;
}

static int is_variable_name(const char *text) {
    if (*text == '\0') {
        return 0;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (!isalpha((unsigned char)*cursor)) {
            return 0;
        }
    }
    return 1;
}

static void evaluate_expression(const SymbolTable *symbols, const char *expression) {
    Parser parser;
    long long value = 0;

    parser_init(&parser, expression, symbols);
    if (parser_evaluate(&parser, &value)) {
        printf("%lld\n", value);
    } else {
        printf("Error!\n");
    }
}

static void evaluate_assignment(SymbolTable *symbols, char *statement) {
    char *equals = strchr(statement, '=');
    *equals = '\0';

    char *name = trim(statement);
    if (!is_variable_name(name)) {
        printf("Error!\n");
        return;
    }

    Parser parser;
    long long value = 0;
    parser_init(&parser, equals + 1, symbols);
    if (!parser_evaluate(&parser, &value)) {
        printf("Error!\n");
        return;
    }
    symbol_table_set(symbols, name, value);
}

static void process_line(SymbolTable *symbols, char *line) {
    char *comment = strchr(line, '%');
    if (comment != NULL) {
        *comment = '\0';
    }

    char *statement = trim(line);
    if (*statement == '\0') {
        return;
    }
    if (strchr(statement, '=') != NULL) {
        evaluate_assignment(symbols, statement);
    } else {
        evaluate_expression(symbols, statement);
    }
}

int main(void) {
    char line[MAX_LINE_LENGTH];
    SymbolTable symbols;

    symbol_table_init(&symbols);
    while (1) {
        printf("> ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            break;
        }
        process_line(&symbols, line);
    }
    symbol_table_free(&symbols);
    return 0;
}
