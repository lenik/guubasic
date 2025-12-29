#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/editor.h"
#include "../ahcon/ahcon.h"

/* Editor implementation */
int editor_init(editor_state_t *editor, hal_t *hal, basic_state_t *basic) {
    if (!editor || !hal || !basic) return -1;
    
    memset(editor, 0, sizeof(editor_state_t));
    editor->mode = EDITOR_MODE_COMMAND;
    editor->hal = hal;
    editor->basic = basic;
    editor->screen_rows = 24;
    editor->screen_cols = 80;
    
    return 0;
}

void editor_cleanup(editor_state_t *editor) {
    if (!editor) return;
    /* Nothing to clean up for now */
}

void editor_main_loop(editor_state_t *editor) {
    if (!editor || !editor->hal) return;
    
    editor_display_screen(editor);
    
    while (1) {
        int key = input_get_key();
        if (key == -1) continue;
        
        editor_handle_key(editor, key);
        
        if (key == KEY_ESC && editor->mode == EDITOR_MODE_COMMAND) {
            break; /* Exit editor */
        }
    }
}

void editor_handle_key(editor_state_t *editor, int key) {
    if (!editor) return;
    
    switch (editor->mode) {
        case EDITOR_MODE_COMMAND:
            if (key == KEY_ENTER) {
                editor_process_command(editor, editor->input_buffer);
                memset(editor->input_buffer, 0, sizeof(editor->input_buffer));
                editor->cursor_pos = 0;
                editor_display_screen(editor);
            } else if (key == 8 || key == 127) { /* Backspace */
                if (editor->cursor_pos > 0) {
                    editor->cursor_pos--;
                    editor->input_buffer[editor->cursor_pos] = '\0';
                    editor_display_screen(editor);
                }
            } else if (key >= 32 && key < 127) { /* Printable characters */
                if (editor->cursor_pos < MAX_LINE_LENGTH - 1) {
                    editor->input_buffer[editor->cursor_pos++] = key;
                    editor->input_buffer[editor->cursor_pos] = '\0';
                    editor_display_screen(editor);
                }
            } else if (key == KEY_F5) {
                cmd_run(editor);
            } else if (key == KEY_F9) {
                cmd_debug(editor);
            }
            break;
            
        case EDITOR_MODE_RUN:
            /* Program is running, limited interaction */
            if (key == KEY_ESC) {
                editor->basic->running = 0;
                editor->mode = EDITOR_MODE_COMMAND;
                editor_display_screen(editor);
            }
            break;
            
        case EDITOR_MODE_DEBUG:
            if (key == KEY_F9) { /* Step */
                basic_step(editor->basic);
                editor_display_screen(editor);
            } else if (key == KEY_ESC) {
                editor->basic->running = 0;
                editor->mode = EDITOR_MODE_COMMAND;
                editor_display_screen(editor);
            }
            break;
            
        default:
            break;
    }
}

void editor_display_screen(editor_state_t *editor) {
    if (!editor || !editor->hal) return;
    
    /* Clear screen */
    output_clear();
    
    /* Display title */
    output_set_color(7);
    output_set_background_color(0); /* White on black */
    output_print("GuuBasic IDE v1.0\n");
    output_print("================\n\n");
    
    /* Display program if any */
    if (editor->basic->line_count > 0) {
        editor_display_program(editor);
    } else {
        output_print("No program loaded.\n\n");
    }
    
    /* Display status */
    editor_display_status(editor);
    
    /* Display command prompt */
    output_print("\nCommand: ");
    output_print(editor->input_buffer);
}

void editor_display_status(editor_state_t *editor) {
    if (!editor || !editor->hal) return;
    
    char status[256];
    const char *mode_str = "COMMAND";
    
    switch (editor->mode) {
        case EDITOR_MODE_COMMAND: mode_str = "COMMAND"; break;
        case EDITOR_MODE_EDIT: mode_str = "EDIT"; break;
        case EDITOR_MODE_RUN: mode_str = "RUN"; break;
        case EDITOR_MODE_DEBUG: mode_str = "DEBUG"; break;
    }
    
    snprintf(status, sizeof(status), 
             "Mode: %s | Lines: %d | Variables: %d | Display: %s\n",
             mode_str, 
             editor->basic->line_count,
             editor->basic->variable_count,
             (editor->hal->current_mode == DISPLAY_MODE_TEXT) ? "TEXT" : "GRAPHICS");
    
    output_set_color(6);
    output_set_background_color(0); /* Yellow on black */
    output_print(status);
    output_set_color(7); /* Reset to white */
    
    if (editor->mode == EDITOR_MODE_COMMAND) {
        output_print("Commands: RUN, LIST, NEW, LOAD <file>, SAVE <file>, HELP, EXIT\n");
        output_print("Keys: F5=Run, F9=Debug, ESC=Exit\n");
    }
}

void editor_display_program(editor_state_t *editor) {
    if (!editor || !editor->hal || !editor->basic) return;
    
    int start_line = editor->scroll_offset;
    int end_line = start_line + 15; /* Show 15 lines */
    
    if (end_line > editor->basic->line_count) {
        end_line = editor->basic->line_count;
    }
    
    for (int i = start_line; i < end_line; i++) {
        char line_display[1024];
        char marker = ' ';
        
        /* Mark current line in debug mode */
        if (editor->mode == EDITOR_MODE_DEBUG && 
            editor->basic->current_line == i) {
            marker = '>';
        }
        
        /* Mark breakpoints */
        if (basic_is_breakpoint(editor->basic, editor->basic->lines[i].line_number)) {
            marker = '*';
        }
        
        snprintf(line_display, sizeof(line_display), "%c%4d %s\n",
                marker,
                editor->basic->lines[i].line_number,
                editor->basic->lines[i].text);
        
        output_print(line_display);
    }
}

void editor_process_command(editor_state_t *editor, const char *command) {
    if (!editor || !command) return;
    
    /* Skip leading whitespace */
    while (isspace(*command)) command++;
    if (!*command) return;
    
    /* Parse command */
    char cmd[64];
    char arg[256];
    int parsed = sscanf(command, "%63s %255s", cmd, arg);
    
    /* Convert to uppercase */
    for (char *p = cmd; *p; p++) *p = toupper(*p);
    
    if (strcmp(cmd, "RUN") == 0) {
        cmd_run(editor);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(editor);
    } else if (strcmp(cmd, "NEW") == 0) {
        cmd_new(editor);
    } else if (strcmp(cmd, "LOAD") == 0) {
        if (parsed > 1) {
            cmd_load(editor, arg);
        } else {
            output_print("Usage: LOAD <filename>\n");
        }
    } else if (strcmp(cmd, "SAVE") == 0) {
        if (parsed > 1) {
            cmd_save(editor, arg);
        } else {
            output_print("Usage: SAVE <filename>\n");
        }
    } else if (strcmp(cmd, "DEBUG") == 0) {
        cmd_debug(editor);
    } else if (strcmp(cmd, "HELP") == 0) {
        cmd_help(editor);
    } else if (strcmp(cmd, "EXIT") == 0) {
        exit(0);
    } else {
        /* Try to parse as BASIC line */
        basic_parse_line(editor->basic, command);
    }
}

/* Command implementations */
void cmd_run(editor_state_t *editor) {
    if (!editor || !editor->basic) return;
    
    if (editor->basic->line_count == 0) {
        output_print("No program to run.\n");
        return;
    }
    
    editor->mode = EDITOR_MODE_RUN;
    output_print("Running program...\n");
    
    int result = basic_run_program(editor->basic);
    
    if (result < 0) {
        output_print("Runtime error occurred.\n");
    } else {
        output_print("Program completed.\n");
    }
    
    editor->mode = EDITOR_MODE_COMMAND;
}

void cmd_list(editor_state_t *editor) {
    if (!editor || !editor->basic) return;
    
    if (editor->basic->line_count == 0) {
        output_print("No program loaded.\n");
        return;
    }
    
    basic_list_program(editor->basic);
}

void cmd_new(editor_state_t *editor) {
    if (!editor || !editor->basic) return;
    
    basic_clear_program(editor->basic);
    output_print("Program cleared.\n");
}

void cmd_load(editor_state_t *editor, const char *filename) {
    if (!editor || !filename) return;
    
    FILE *file = fopen(filename, "r");
    if (!file) {
        output_print("Error: Could not open file.\n");
        return;
    }
    
    basic_clear_program(editor->basic);
    
    char line[MAX_LINE_LENGTH];
    int loaded_lines = 0;
    
    while (fgets(line, sizeof(line), file)) {
        /* Remove newline */
        char *newline = strchr(line, '\n');
        if (newline) *newline = '\0';
        
        if (basic_parse_line(editor->basic, line) == 0) {
            loaded_lines++;
        }
    }
    
    fclose(file);
    
    char msg[256];
    snprintf(msg, sizeof(msg), "Loaded %d lines from %s\n", loaded_lines, filename);
    output_print(msg);
}

void cmd_save(editor_state_t *editor, const char *filename) {
    if (!editor || !filename || !editor->basic) return;
    
    if (editor->basic->line_count == 0) {
        output_print("No program to save.\n");
        return;
    }
    
    FILE *file = fopen(filename, "w");
    if (!file) {
        output_print("Error: Could not create file.\n");
        return;
    }
    
    for (int i = 0; i < editor->basic->line_count; i++) {
        fprintf(file, "%d %s\n", 
                editor->basic->lines[i].line_number,
                editor->basic->lines[i].text);
    }
    
    fclose(file);
    
    char msg[256];
    snprintf(msg, sizeof(msg), "Saved %d lines to %s\n", 
             editor->basic->line_count, filename);
    output_print(msg);
}

void cmd_debug(editor_state_t *editor) {
    if (!editor || !editor->basic) return;
    
    if (editor->basic->line_count == 0) {
        output_print("No program to debug.\n");
        return;
    }
    
    editor->mode = EDITOR_MODE_DEBUG;
    editor->basic->debug_mode = 1;
    editor->basic->running = 1;
    editor->basic->current_line = 0;
    
    output_print("Debug mode. F9=Step, ESC=Exit\n");
}

void cmd_help(editor_state_t *editor) {
    if (!editor) return;
    
    const char *help_text = 
        "GuuBasic Commands:\n"
        "=================\n"
        "RUN          - Run the current program\n"
        "LIST         - List the current program\n"
        "NEW          - Clear the current program\n"
        "LOAD <file>  - Load a program from file\n"
        "SAVE <file>  - Save the current program to file\n"
        "DEBUG        - Start debugging the program\n"
        "HELP         - Show this help\n"
        "EXIT         - Exit GuuBasic\n\n"
        "BASIC Commands:\n"
        "===============\n"
        "PRINT <expr> - Print expression\n"
        "INPUT <var>  - Input to variable\n"
        "LET <var>=<expr> - Assign value to variable\n"
        "SCREEN <mode>    - Switch display mode (0=text, 1=graphics)\n"
        "CLS          - Clear screen\n"
        "PSET (x,y),color - Set pixel\n"
        "LINE (x1,y1)-(x2,y2),color - Draw line\n"
        "END          - End program\n\n"
        "To add program lines, type: <line_number> <BASIC_statement>\n"
        "Example: 10 PRINT \"Hello World\"\n\n";
    
    output_print(help_text);
}
