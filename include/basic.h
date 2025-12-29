#ifndef BASIC_H
#define BASIC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Maximum line length and program size */
#define MAX_LINE_LENGTH 1024
#define MAX_PROGRAM_LINES 10000
#define MAX_VARIABLES 1000
#define MAX_IDENTIFIER_LENGTH 32

/* BASIC token types */
typedef enum {
    TOKEN_UNKNOWN = 0,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_DELIMITER,
    TOKEN_EOF
} token_type_t;

/* BASIC keywords */
typedef enum {
    KW_PRINT = 1,
    KW_INPUT,
    KW_LET,
    KW_IF,
    KW_THEN,
    KW_ELSE,
    KW_FOR,
    KW_TO,
    KW_NEXT,
    KW_WHILE,
    KW_WEND,
    KW_GOTO,
    KW_GOSUB,
    KW_RETURN,
    KW_END,
    KW_RUN,
    KW_LIST,
    KW_NEW,
    KW_LOAD,
    KW_SAVE,
    KW_SCREEN,
    KW_PSET,
    KW_LINE,
    KW_CIRCLE,
    KW_CLS,
    KW_LOCATE
} keyword_t;

/* Variable types */
typedef enum {
    VAR_NUMBER,
    VAR_STRING
} var_type_t;

/* Variable structure */
typedef struct {
    char name[MAX_IDENTIFIER_LENGTH];
    var_type_t type;
    union {
        double number;
        char *string;
    } value;
} variable_t;

/* Token structure */
typedef struct {
    token_type_t type;
    char *text;
    double number_value;
    keyword_t keyword;
} token_t;

/* Program line structure */
typedef struct {
    int line_number;
    char *text;
    token_t *tokens;
    int token_count;
} program_line_t;

/* BASIC interpreter state */
typedef struct {
    program_line_t lines[MAX_PROGRAM_LINES];
    int line_count;
    variable_t variables[MAX_VARIABLES];
    int variable_count;
    int current_line;
    int running;
    int debug_mode;
    int breakpoints[MAX_PROGRAM_LINES];
    int breakpoint_count;
    
    /* Control flow state */
    int return_line;
    variable_t *loop_var;
    double loop_end;
    double loop_step;
    int loop_start_line;
    int while_start_line;
} basic_state_t;

/* Function prototypes */
int basic_init(basic_state_t *state);
void basic_cleanup(basic_state_t *state);
int basic_parse_line(basic_state_t *state, const char *line);
int basic_execute_line(basic_state_t *state, int line_index);
int basic_execute_tokens(basic_state_t *state, token_t *tokens, int token_count);
int basic_run_program(basic_state_t *state);
void basic_list_program(basic_state_t *state);
void basic_clear_program(basic_state_t *state);

/* Tokenizer functions */
int tokenize_line(const char *line, token_t **tokens);
void free_tokens(token_t *tokens, int count);
keyword_t get_keyword(const char *text);

/* Variable management */
variable_t* find_variable(basic_state_t *state, const char *name);
variable_t* create_variable(basic_state_t *state, const char *name, var_type_t type);
void set_variable_number(variable_t *var, double value);
void set_variable_string(variable_t *var, const char *value);

/* Expression evaluation */
double evaluate_expression(basic_state_t *state, token_t *tokens, int start, int end);

/* Debugger functions */
void basic_set_breakpoint(basic_state_t *state, int line_number);
void basic_clear_breakpoint(basic_state_t *state, int line_number);
int basic_is_breakpoint(basic_state_t *state, int line_number);
void basic_step(basic_state_t *state);

#endif /* BASIC_H */
