#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <math.h>
#include "../include/basic.h"
#include "../include/hal.h"
#include "../ahcon/ahcon.h"

/* External HAL reference */
extern hal_t *g_hal;

/* Keyword lookup table */
static const struct {
    const char *name;
    keyword_t keyword;
} keywords[] = {
    {"PRINT", KW_PRINT}, {"INPUT", KW_INPUT}, {"LET", KW_LET},
    {"IF", KW_IF}, {"THEN", KW_THEN}, {"ELSE", KW_ELSE},
    {"FOR", KW_FOR}, {"TO", KW_TO}, {"NEXT", KW_NEXT},
    {"WHILE", KW_WHILE}, {"WEND", KW_WEND}, {"GOTO", KW_GOTO},
    {"GOSUB", KW_GOSUB}, {"RETURN", KW_RETURN}, {"END", KW_END},
    {"RUN", KW_RUN}, {"LIST", KW_LIST}, {"NEW", KW_NEW},
    {"LOAD", KW_LOAD}, {"SAVE", KW_SAVE}, {"SCREEN", KW_SCREEN},
    {"PSET", KW_PSET}, {"LINE", KW_LINE}, {"CIRCLE", KW_CIRCLE},
    {"CLS", KW_CLS}, {"LOCATE", KW_LOCATE},
    {NULL, 0}
};

/* Function prototypes */
static int execute_print(basic_state_t *state, token_t *tokens, int token_count);
static int execute_input(basic_state_t *state, token_t *tokens, int token_count);
static int execute_let(basic_state_t *state, token_t *tokens, int token_count);
static int execute_if(basic_state_t *state, token_t *tokens, int token_count);
static int execute_for(basic_state_t *state, token_t *tokens, int token_count);
static int execute_next(basic_state_t *state, token_t *tokens, int token_count);
static int execute_while(basic_state_t *state, token_t *tokens, int token_count);
static int execute_wend(basic_state_t *state, token_t *tokens, int token_count);
static int execute_goto(basic_state_t *state, token_t *tokens, int token_count);
static int execute_gosub(basic_state_t *state, token_t *tokens, int token_count);
static int execute_return(basic_state_t *state, token_t *tokens, int token_count);
static int execute_screen(basic_state_t *state, token_t *tokens, int token_count);
static int execute_cls(basic_state_t *state, token_t *tokens, int token_count);
static int execute_pset(basic_state_t *state, token_t *tokens, int token_count);
static int execute_line(basic_state_t *state, token_t *tokens, int token_count);
static int execute_locate(basic_state_t *state, token_t *tokens, int token_count);
static int find_line_index(basic_state_t *state, int line_number);
static char* read_input_line(void);

/* BASIC interpreter initialization */
int basic_init(basic_state_t *state) {
    if (!state) return -1;
    
    memset(state, 0, sizeof(basic_state_t));
    state->current_line = -1;
    state->running = 0;
    state->debug_mode = 0;
    
    return 0;
}

void basic_cleanup(basic_state_t *state) {
    if (!state) return;
    
    /* Free program lines */
    for (int i = 0; i < state->line_count; i++) {
        if (state->lines[i].text) {
            free(state->lines[i].text);
        }
        if (state->lines[i].tokens) {
            free_tokens(state->lines[i].tokens, state->lines[i].token_count);
        }
    }
    
    /* Free variables */
    for (int i = 0; i < state->variable_count; i++) {
        if (state->variables[i].type == VAR_STRING && state->variables[i].value.string) {
            free(state->variables[i].value.string);
        }
    }
    
    memset(state, 0, sizeof(basic_state_t));
}

/* Tokenizer implementation */
keyword_t get_keyword(const char *text) {
    for (int i = 0; keywords[i].name; i++) {
        if (strcasecmp(text, keywords[i].name) == 0) {
            return keywords[i].keyword;
        }
    }
    return 0;
}

int tokenize_line(const char *line, token_t **tokens) {
    if (!line || !tokens) return 0;
    
    int capacity = 32;
    int count = 0;
    *tokens = malloc(capacity * sizeof(token_t));
    
    const char *p = line;
    char buffer[256];
    
    while (*p) {
        /* Skip whitespace */
        while (isspace(*p)) p++;
        if (!*p) break;
        
        /* Reallocate if needed */
        if (count >= capacity) {
            capacity *= 2;
            *tokens = realloc(*tokens, capacity * sizeof(token_t));
        }
        
        token_t *token = &(*tokens)[count++];
        memset(token, 0, sizeof(token_t));
        
        /* String literals */
        if (*p == '"') {
            p++; /* Skip opening quote */
            int i = 0;
            while (*p && *p != '"' && i < sizeof(buffer) - 1) {
                buffer[i++] = *p++;
            }
            buffer[i] = '\0';
            if (*p == '"') p++; /* Skip closing quote */
            
            token->type = TOKEN_STRING;
            token->text = strdup(buffer);
        }
        /* Numbers */
        else if (isdigit(*p) || (*p == '.' && isdigit(p[1]))) {
            int i = 0;
            while ((isdigit(*p) || *p == '.') && i < sizeof(buffer) - 1) {
                buffer[i++] = *p++;
            }
            buffer[i] = '\0';
            
            token->type = TOKEN_NUMBER;
            token->text = strdup(buffer);
            token->number_value = atof(buffer);
        }
        /* Identifiers and keywords */
        else if (isalpha(*p) || *p == '_') {
            int i = 0;
            while ((isalnum(*p) || *p == '_') && i < sizeof(buffer) - 1) {
                buffer[i++] = toupper(*p++);
            }
            buffer[i] = '\0';
            
            keyword_t kw = get_keyword(buffer);
            if (kw) {
                token->type = TOKEN_KEYWORD;
                token->keyword = kw;
            } else {
                token->type = TOKEN_IDENTIFIER;
            }
            token->text = strdup(buffer);
        }
        /* Operators and delimiters */
        else {
            buffer[0] = *p++;
            buffer[1] = '\0';
            
            if (strchr("+-*/=<>(),:;", buffer[0])) {
                token->type = strchr("+-*/=<>", buffer[0]) ? TOKEN_OPERATOR : TOKEN_DELIMITER;
            } else {
                token->type = TOKEN_UNKNOWN;
            }
            token->text = strdup(buffer);
        }
    }
    
    return count;
}

void free_tokens(token_t *tokens, int count) {
    if (!tokens) return;
    
    for (int i = 0; i < count; i++) {
        if (tokens[i].text) {
            free(tokens[i].text);
        }
    }
    free(tokens);
}

/* Program management */
int basic_parse_line(basic_state_t *state, const char *line) {
    if (!state || !line) return -1;
    
    /* Skip empty lines */
    while (isspace(*line)) line++;
    if (!*line) return 0;
    
    /* Check if line starts with a number (numbered line) */
    int line_number = -1;
    const char *p = line;
    if (isdigit(*p)) {
        line_number = atoi(p);
        while (isdigit(*p)) p++;
        while (isspace(*p)) p++;
    }
    
    /* If no line number, execute immediately */
    if (line_number == -1) {
        token_t *tokens;
        int token_count = tokenize_line(line, &tokens);
        if (token_count > 0) {
            int result = basic_execute_tokens(state, tokens, token_count);
            free_tokens(tokens, token_count);
            return result;
        }
        return 0;
    }
    
    /* Find or create program line */
    int line_index = -1;
    for (int i = 0; i < state->line_count; i++) {
        if (state->lines[i].line_number == line_number) {
            line_index = i;
            break;
        }
        if (state->lines[i].line_number > line_number) {
            /* Insert new line here */
            for (int j = state->line_count; j > i; j--) {
                state->lines[j] = state->lines[j-1];
            }
            line_index = i;
            state->line_count++;
            break;
        }
    }
    
    /* Add at end if not found */
    if (line_index == -1) {
        line_index = state->line_count++;
    }
    
    /* Store the line */
    program_line_t *prog_line = &state->lines[line_index];
    if (prog_line->text) free(prog_line->text);
    if (prog_line->tokens) free_tokens(prog_line->tokens, prog_line->token_count);
    
    prog_line->line_number = line_number;
    prog_line->text = strdup(p);
    prog_line->token_count = tokenize_line(p, &prog_line->tokens);
    
    return 0;
}

int basic_execute_tokens(basic_state_t *state, token_t *tokens, int token_count) {
    if (!state || !tokens || token_count == 0) return -1;
    
    /* Check first token for command */
    if (tokens[0].type != TOKEN_KEYWORD) {
        return -1; /* Invalid command */
    }
    
    switch (tokens[0].keyword) {
        case KW_PRINT:
            return execute_print(state, tokens, token_count);
        case KW_INPUT:
            return execute_input(state, tokens, token_count);
        case KW_LET:
            return execute_let(state, tokens, token_count);
        case KW_IF:
            return execute_if(state, tokens, token_count);
        case KW_FOR:
            return execute_for(state, tokens, token_count);
        case KW_NEXT:
            return execute_next(state, tokens, token_count);
        case KW_WHILE:
            return execute_while(state, tokens, token_count);
        case KW_WEND:
            return execute_wend(state, tokens, token_count);
        case KW_GOTO:
            return execute_goto(state, tokens, token_count);
        case KW_GOSUB:
            return execute_gosub(state, tokens, token_count);
        case KW_RETURN:
            return execute_return(state, tokens, token_count);
        case KW_SCREEN:
            return execute_screen(state, tokens, token_count);
        case KW_CLS:
            return execute_cls(state, tokens, token_count);
        case KW_PSET:
            return execute_pset(state, tokens, token_count);
        case KW_LINE:
            return execute_line(state, tokens, token_count);
        case KW_LOCATE:
            return execute_locate(state, tokens, token_count);
        case KW_END:
            state->running = 0;
            return 0;
        default:
            return -1; /* Unknown command */
    }
}

int basic_execute_line(basic_state_t *state, int line_index) {
    if (!state || line_index < 0 || line_index >= state->line_count) return -1;
    
    program_line_t *line = &state->lines[line_index];
    return basic_execute_tokens(state, line->tokens, line->token_count);
}

int basic_run_program(basic_state_t *state) {
    if (!state) return -1;
    
    state->running = 1;
    state->current_line = 0;
    
    while (state->running && state->current_line < state->line_count) {
        /* Check for breakpoint */
        if (state->debug_mode && basic_is_breakpoint(state, state->lines[state->current_line].line_number)) {
            if (g_hal && g_hal->current_mode == DISPLAY_MODE_TEXT) {
                output_print("Breakpoint hit. Press any key to continue...\n");
                input_get_key();
            }
        }
        
        int result = basic_execute_line(state, state->current_line);
        if (result < 0) {
            state->running = 0;
            return result;
        }
        
        state->current_line++;
    }
    
    state->running = 0;
    return 0;
}

void basic_list_program(basic_state_t *state) {
    if (!state || !g_hal) return;
    
    char buffer[1024];
    for (int i = 0; i < state->line_count; i++) {
        snprintf(buffer, sizeof(buffer), "%d %s\n", 
                state->lines[i].line_number, state->lines[i].text);
        
        if (g_hal->current_mode == DISPLAY_MODE_TEXT) {
            output_print(buffer);
        } else {
            g_hal->graphics.display_output(buffer);
        }
    }
}

void basic_clear_program(basic_state_t *state) {
    if (!state) return;
    
    for (int i = 0; i < state->line_count; i++) {
        if (state->lines[i].text) free(state->lines[i].text);
        if (state->lines[i].tokens) free_tokens(state->lines[i].tokens, state->lines[i].token_count);
    }
    
    state->line_count = 0;
    state->current_line = -1;
}

/* Variable management */
variable_t* find_variable(basic_state_t *state, const char *name) {
    if (!state || !name) return NULL;
    
    for (int i = 0; i < state->variable_count; i++) {
        if (strcasecmp(state->variables[i].name, name) == 0) {
            return &state->variables[i];
        }
    }
    return NULL;
}

variable_t* create_variable(basic_state_t *state, const char *name, var_type_t type) {
    if (!state || !name || state->variable_count >= MAX_VARIABLES) return NULL;
    
    variable_t *var = &state->variables[state->variable_count++];
    strncpy(var->name, name, MAX_IDENTIFIER_LENGTH - 1);
    var->name[MAX_IDENTIFIER_LENGTH - 1] = '\0';
    var->type = type;
    
    if (type == VAR_NUMBER) {
        var->value.number = 0.0;
    } else {
        var->value.string = strdup("");
    }
    
    return var;
}

void set_variable_number(variable_t *var, double value) {
    if (!var) return;
    
    if (var->type == VAR_STRING && var->value.string) {
        free(var->value.string);
    }
    
    var->type = VAR_NUMBER;
    var->value.number = value;
}

void set_variable_string(variable_t *var, const char *value) {
    if (!var || !value) return;
    
    if (var->type == VAR_STRING && var->value.string) {
        free(var->value.string);
    }
    
    var->type = VAR_STRING;
    var->value.string = strdup(value);
}

/* Command implementations */
static int execute_print(basic_state_t *state, token_t *tokens, int token_count) {
    if (!g_hal) return -1;
    
    char output[1024] = "";
    int pos = 1; /* Skip PRINT keyword */
    
    while (pos < token_count) {
        if (tokens[pos].type == TOKEN_STRING) {
            strcat(output, tokens[pos].text);
        } else if (tokens[pos].type == TOKEN_NUMBER) {
            char num_str[64];
            snprintf(num_str, sizeof(num_str), "%.6g", tokens[pos].number_value);
            strcat(output, num_str);
        } else if (tokens[pos].type == TOKEN_IDENTIFIER) {
            variable_t *var = find_variable(state, tokens[pos].text);
            if (var) {
                if (var->type == VAR_NUMBER) {
                    char num_str[64];
                    snprintf(num_str, sizeof(num_str), "%.6g", var->value.number);
                    strcat(output, num_str);
                } else {
                    strcat(output, var->value.string);
                }
            }
        }
        pos++;
        
        if (pos < token_count && tokens[pos].type == TOKEN_DELIMITER && 
            strcmp(tokens[pos].text, ",") == 0) {
            strcat(output, " ");
            pos++;
        }
    }
    
    strcat(output, "\n");
    
    if (g_hal->current_mode == DISPLAY_MODE_TEXT) {
        output_print(output);
    } else {
        g_hal->graphics.display_output(output);
    }
    
    return 0;
}

static int execute_input(basic_state_t *state, token_t *tokens, int token_count) {
    if (!g_hal || token_count < 2) return -1;
    
    /* Simple INPUT implementation */
    if (tokens[1].type == TOKEN_IDENTIFIER) {
        if (g_hal->current_mode == DISPLAY_MODE_TEXT) {
            output_print("? ");
        }
        
        char *input = read_input_line();
        if (input) {
            variable_t *var = find_variable(state, tokens[1].text);
            if (!var) {
                var = create_variable(state, tokens[1].text, VAR_STRING);
            }
            
            /* Try to parse as number first */
            char *endptr;
            double num_val = strtod(input, &endptr);
            if (*endptr == '\0') {
                set_variable_number(var, num_val);
            } else {
                set_variable_string(var, input);
            }
            
            free(input);
        }
    }
    
    return 0;
}

static int execute_let(basic_state_t *state, token_t *tokens, int token_count) {
    if (token_count < 4) return -1; /* LET var = value */
    
    if (tokens[1].type != TOKEN_IDENTIFIER) return -1;
    if (tokens[2].type != TOKEN_OPERATOR || strcmp(tokens[2].text, "=") != 0) return -1;
    
    variable_t *var = find_variable(state, tokens[1].text);
    if (!var) {
        var = create_variable(state, tokens[1].text, VAR_NUMBER);
    }
    
    if (tokens[3].type == TOKEN_NUMBER) {
        set_variable_number(var, tokens[3].number_value);
    } else if (tokens[3].type == TOKEN_STRING) {
        set_variable_string(var, tokens[3].text);
    }
    
    return 0;
}

static int execute_screen(basic_state_t *state __attribute__((unused)), token_t *tokens, int token_count) {
    if (!g_hal) return -1;
    
    int mode = DISPLAY_MODE_GRAPHICS;
    if (token_count > 1 && tokens[1].type == TOKEN_NUMBER) {
        mode = (int)tokens[1].number_value;
    }
    
    hal_set_mode(g_hal, mode);
    return 0;
}

static int execute_cls(basic_state_t *state __attribute__((unused)), token_t *tokens __attribute__((unused)), int token_count __attribute__((unused))) {
    if (!g_hal) return -1;
    
    if (g_hal->current_mode == DISPLAY_MODE_TEXT) {
        output_clear();
    } else {
        g_hal->graphics.clear_screen(0x000000); /* Black */
    }
    
    return 0;
}

static int execute_pset(basic_state_t *state __attribute__((unused)), token_t *tokens, int token_count) {
    if (!g_hal || token_count < 6) return -1; /* PSET (x,y),color */
    
    if (g_hal->current_mode == DISPLAY_MODE_GRAPHICS) {
        int x = (int)tokens[2].number_value;
        int y = (int)tokens[4].number_value;
        uint32_t color = 0xFFFFFF; /* Default white */
        
        if (token_count > 6 && tokens[6].type == TOKEN_NUMBER) {
            color = (uint32_t)tokens[6].number_value;
        }
        
        g_hal->graphics.set_pixel(x, y, color);
    }
    
    return 0;
}

static int execute_line(basic_state_t *state __attribute__((unused)), token_t *tokens, int token_count) {
    if (!g_hal || token_count < 8) return -1; /* LINE (x1,y1)-(x2,y2),color */
    
    if (g_hal->current_mode == DISPLAY_MODE_GRAPHICS) {
        int x1 = (int)tokens[2].number_value;
        int y1 = (int)tokens[4].number_value;
        int x2 = (int)tokens[7].number_value;
        int y2 = (int)tokens[9].number_value;
        uint32_t color = 0xFFFFFF; /* Default white */
        
        if (token_count > 11 && tokens[11].type == TOKEN_NUMBER) {
            color = (uint32_t)tokens[11].number_value;
        }
        
        g_hal->graphics.draw_line(x1, y1, x2, y2, color);
    }
    
    return 0;
}

/* Helper functions */
double evaluate_expression(basic_state_t *state, token_t *tokens, int start, int end) {
    /* Simple expression evaluator - handles numbers, variables, and basic arithmetic */
    if (start >= end) return 0.0;
    
    if (start == end - 1) {
        /* Single token */
        if (tokens[start].type == TOKEN_NUMBER) {
            return tokens[start].number_value;
        } else if (tokens[start].type == TOKEN_IDENTIFIER) {
            variable_t *var = find_variable(state, tokens[start].text);
            return var ? var->value.number : 0.0;
        }
        return 0.0;
    }
    
    /* Simple left-to-right evaluation for now */
    double result = evaluate_expression(state, tokens, start, start + 1);
    
    for (int i = start + 1; i < end - 1; i += 2) {
        if (tokens[i].type == TOKEN_OPERATOR) {
            double operand = evaluate_expression(state, tokens, i + 1, i + 2);
            
            switch (tokens[i].text[0]) {
                case '+': result += operand; break;
                case '-': result -= operand; break;
                case '*': result *= operand; break;
                case '/': result = (operand != 0) ? result / operand : 0; break;
                case '=': return (result == operand) ? 1.0 : 0.0;
                case '<': return (result < operand) ? 1.0 : 0.0;
                case '>': return (result > operand) ? 1.0 : 0.0;
            }
        }
    }
    
    return result;
}

static int find_line_index(basic_state_t *state, int line_number) {
    for (int i = 0; i < state->line_count; i++) {
        if (state->lines[i].line_number == line_number) {
            return i;
        }
    }
    return -1;
}

static int execute_if(basic_state_t *state, token_t *tokens, int token_count) {
    /* IF condition THEN statement [ELSE statement] */
    if (token_count < 4) return -1;
    
    /* Find THEN keyword */
    int then_pos = -1;
    int else_pos = -1;
    
    for (int i = 1; i < token_count; i++) {
        if (tokens[i].type == TOKEN_KEYWORD) {
            if (tokens[i].keyword == KW_THEN) {
                then_pos = i;
            } else if (tokens[i].keyword == KW_ELSE) {
                else_pos = i;
            }
        }
    }
    
    if (then_pos == -1) return -1;
    
    /* Evaluate condition */
    double condition = evaluate_expression(state, tokens, 1, then_pos);
    
    if (condition != 0.0) {
        /* Execute THEN part */
        int end_pos = (else_pos != -1) ? else_pos : token_count;
        if (then_pos + 1 < end_pos) {
            return basic_execute_tokens(state, &tokens[then_pos + 1], end_pos - then_pos - 1);
        }
    } else if (else_pos != -1) {
        /* Execute ELSE part */
        if (else_pos + 1 < token_count) {
            return basic_execute_tokens(state, &tokens[else_pos + 1], token_count - else_pos - 1);
        }
    }
    
    return 0;
}

static int execute_goto(basic_state_t *state, token_t *tokens, int token_count) {
    if (token_count < 2 || tokens[1].type != TOKEN_NUMBER) return -1;
    
    int target_line = (int)tokens[1].number_value;
    int line_index = find_line_index(state, target_line);
    
    if (line_index == -1) return -1;
    
    state->current_line = line_index - 1; /* -1 because it will be incremented */
    return 0;
}

static int execute_gosub(basic_state_t *state, token_t *tokens, int token_count) {
    if (token_count < 2 || tokens[1].type != TOKEN_NUMBER) return -1;
    
    /* Push return address to call stack (simplified - using a single return address) */
    state->return_line = state->current_line;
    
    int target_line = (int)tokens[1].number_value;
    int line_index = find_line_index(state, target_line);
    
    if (line_index == -1) return -1;
    
    state->current_line = line_index - 1; /* -1 because it will be incremented */
    return 0;
}

static int execute_return(basic_state_t *state, token_t *tokens __attribute__((unused)), int token_count __attribute__((unused))) {
    state->current_line = state->return_line;
    return 0;
}

static int execute_for(basic_state_t *state, token_t *tokens, int token_count) {
    /* FOR variable = start TO end [STEP increment] */
    if (token_count < 6) return -1;
    
    if (tokens[1].type != TOKEN_IDENTIFIER || 
        tokens[2].type != TOKEN_OPERATOR || strcmp(tokens[2].text, "=") != 0 ||
        tokens[4].type != TOKEN_KEYWORD || tokens[4].keyword != KW_TO) {
        return -1;
    }
    
    /* Create or find loop variable */
    variable_t *var = find_variable(state, tokens[1].text);
    if (!var) {
        var = create_variable(state, tokens[1].text, VAR_NUMBER);
    }
    
    /* Set initial value */
    double start_val = evaluate_expression(state, tokens, 3, 4);
    set_variable_number(var, start_val);
    
    /* Store loop info (simplified - single loop support) */
    state->loop_var = var;
    state->loop_end = evaluate_expression(state, tokens, 5, (token_count > 7 && tokens[6].keyword == KW_TO) ? 7 : token_count);
    state->loop_step = 1.0;
    
    /* Check for STEP */
    for (int i = 6; i < token_count - 1; i++) {
        if (tokens[i].type == TOKEN_IDENTIFIER && strcasecmp(tokens[i].text, "STEP") == 0) {
            state->loop_step = evaluate_expression(state, tokens, i + 1, token_count);
            break;
        }
    }
    
    state->loop_start_line = state->current_line;
    return 0;
}

static int execute_next(basic_state_t *state, token_t *tokens __attribute__((unused)), int token_count __attribute__((unused))) {
    if (!state->loop_var) return -1;
    
    /* Increment loop variable */
    state->loop_var->value.number += state->loop_step;
    
    /* Check if loop should continue */
    if ((state->loop_step > 0 && state->loop_var->value.number <= state->loop_end) ||
        (state->loop_step < 0 && state->loop_var->value.number >= state->loop_end)) {
        /* Continue loop */
        state->current_line = state->loop_start_line;
    } else {
        /* End loop */
        state->loop_var = NULL;
    }
    
    return 0;
}

static int execute_while(basic_state_t *state, token_t *tokens, int token_count) {
    /* WHILE condition */
    if (token_count < 2) return -1;
    
    double condition = evaluate_expression(state, tokens, 1, token_count);
    
    if (condition == 0.0) {
        /* Skip to WEND */
        int wend_line = -1;
        for (int i = state->current_line + 1; i < state->line_count; i++) {
            if (state->lines[i].token_count > 0 && 
                state->lines[i].tokens[0].type == TOKEN_KEYWORD &&
                state->lines[i].tokens[0].keyword == KW_WEND) {
                wend_line = i;
                break;
            }
        }
        
        if (wend_line != -1) {
            state->current_line = wend_line;
        }
    } else {
        /* Store while start for WEND */
        state->while_start_line = state->current_line;
    }
    
    return 0;
}

static int execute_wend(basic_state_t *state, token_t *tokens __attribute__((unused)), int token_count __attribute__((unused))) {
    /* Jump back to WHILE */
    state->current_line = state->while_start_line - 1; /* -1 because it will be incremented */
    return 0;
}

static int execute_locate(basic_state_t *state __attribute__((unused)), token_t *tokens, int token_count) {
    if (!g_hal || token_count < 4) return -1;
    
    int row = (int)tokens[1].number_value;
    int col = (int)tokens[3].number_value;
    
    if (g_hal->current_mode == DISPLAY_MODE_TEXT) {
        output_move_cursor(col - 1, row - 1); /* Convert to 0-based */
    }
    
    return 0;
}

static char* read_input_line(void) {
    char *buffer = malloc(256);
    if (!buffer) return NULL;
    
    if (fgets(buffer, 256, stdin)) {
        /* Remove newline */
        char *newline = strchr(buffer, '\n');
        if (newline) *newline = '\0';
        return buffer;
    }
    
    free(buffer);
    return NULL;
}

/* Debugger functions */
void basic_set_breakpoint(basic_state_t *state, int line_number) {
    if (!state || state->breakpoint_count >= MAX_PROGRAM_LINES) return;
    
    /* Check if already exists */
    for (int i = 0; i < state->breakpoint_count; i++) {
        if (state->breakpoints[i] == line_number) return;
    }
    
    state->breakpoints[state->breakpoint_count++] = line_number;
}

void basic_clear_breakpoint(basic_state_t *state, int line_number) {
    if (!state) return;
    
    for (int i = 0; i < state->breakpoint_count; i++) {
        if (state->breakpoints[i] == line_number) {
            /* Shift remaining breakpoints */
            for (int j = i; j < state->breakpoint_count - 1; j++) {
                state->breakpoints[j] = state->breakpoints[j + 1];
            }
            state->breakpoint_count--;
            return;
        }
    }
}

int basic_is_breakpoint(basic_state_t *state, int line_number) {
    if (!state) return 0;
    
    for (int i = 0; i < state->breakpoint_count; i++) {
        if (state->breakpoints[i] == line_number) return 1;
    }
    return 0;
}

void basic_step(basic_state_t *state) {
    if (!state || !state->running) return;
    
    if (state->current_line < state->line_count) {
        basic_execute_line(state, state->current_line);
        state->current_line++;
    } else {
        state->running = 0;
    }
}
