#ifndef EDITOR_H
#define EDITOR_H

#include "hal.h"
#include "basic.h"

/* Editor modes */
typedef enum {
    EDITOR_MODE_COMMAND,
    EDITOR_MODE_EDIT,
    EDITOR_MODE_RUN,
    EDITOR_MODE_DEBUG
} editor_mode_t;

/* Editor state */
typedef struct {
    editor_mode_t mode;
    char input_buffer[MAX_LINE_LENGTH];
    int cursor_pos;
    int current_line;
    int scroll_offset;
    int screen_rows;
    int screen_cols;
    hal_t *hal;
    basic_state_t *basic;
} editor_state_t;

/* Function prototypes */
int editor_init(editor_state_t *editor, hal_t *hal, basic_state_t *basic);
void editor_cleanup(editor_state_t *editor);
void editor_main_loop(editor_state_t *editor);
void editor_handle_key(editor_state_t *editor, int key);
void editor_display_screen(editor_state_t *editor);
void editor_display_status(editor_state_t *editor);
void editor_display_program(editor_state_t *editor);
void editor_process_command(editor_state_t *editor, const char *command);

/* Command functions */
void cmd_run(editor_state_t *editor);
void cmd_list(editor_state_t *editor);
void cmd_new(editor_state_t *editor);
void cmd_load(editor_state_t *editor, const char *filename);
void cmd_save(editor_state_t *editor, const char *filename);
void cmd_debug(editor_state_t *editor);
void cmd_help(editor_state_t *editor);

#endif /* EDITOR_H */
