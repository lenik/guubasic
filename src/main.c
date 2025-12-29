#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "../include/hal.h"
#include "../include/basic.h"
#include "../include/editor.h"
#include "../ahcon/ahcon.h"

/* Global HAL instance */
hal_t *g_hal = NULL;

/* Function prototypes */
static void cleanup_and_exit(int sig);
static void print_banner(void);
static void print_usage(const char *program_name);

int main(int argc, char *argv[]) {
    /* Set up signal handlers */
    signal(SIGINT, cleanup_and_exit);
    signal(SIGTERM, cleanup_and_exit);
    
    /* Initialize HAL */
    g_hal = malloc(sizeof(hal_t));
    if (!g_hal) {
        fprintf(stderr, "Error: Failed to allocate HAL\n");
        return 1;
    }
    
    if (hal_initialize(g_hal) < 0) {
        fprintf(stderr, "Error: Failed to initialize HAL\n");
        free(g_hal);
        return 1;
    }
    
    /* Initialize BASIC interpreter */
    basic_state_t basic_state;
    if (basic_init(&basic_state) < 0) {
        fprintf(stderr, "Error: Failed to initialize BASIC interpreter\n");
        hal_cleanup(g_hal);
        free(g_hal);
        return 1;
    }
    
    /* Initialize editor */
    editor_state_t editor_state;
    if (editor_init(&editor_state, g_hal, &basic_state) < 0) {
        fprintf(stderr, "Error: Failed to initialize editor\n");
        basic_cleanup(&basic_state);
        hal_cleanup(g_hal);
        free(g_hal);
        return 1;
    }
    
    /* Check command line arguments */
    if (argc > 1) {
        if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
            print_usage(argv[0]);
            cleanup_and_exit(0);
        } else {
            /* Try to load the specified file */
            cmd_load(&editor_state, argv[1]);
        }
    }
    
    /* Print banner */
    print_banner();
    
    /* Start the editor main loop */
    editor_main_loop(&editor_state);
    
    /* Cleanup */
    editor_cleanup(&editor_state);
    basic_cleanup(&basic_state);
    hal_cleanup(g_hal);
    free(g_hal);
    
    return 0;
}

static void cleanup_and_exit(int sig) {
    if (g_hal) {
        hal_cleanup(g_hal);
        free(g_hal);
    }
    
    if (sig == SIGINT) {
        printf("\nGuuBasic terminated by user.\n");
    }
    
    exit(0);
}

static void print_banner(void) {
    if (!g_hal) return;
    
    const char *banner = 
        "\n"
        "   ____             ____            _      \n"
        "  / ___|_   _ _   _ | __ )  __ _ ___(_) ___ \n"
        " | |  _| | | | | | ||  _ \\ / _` / __| |/ __|\n"
        " | |_| | |_| | |_| || |_) | (_| \\__ \\ | (__ \n"
        "  \\____|\\__,_|\\__,_||____/ \\__,_|___/_|\\___|\n"
        "\n"
        " GuuBasic IDE, Interpreter & Debugger v1.0\n"
        " ==========================================\n"
        " A minimalist BASIC environment with HAL integration\n"
        " Type HELP for commands, F5 to run, ESC to exit\n\n";
    
    output_print(banner);
}

static void print_usage(const char *program_name) {
    printf("Usage: %s [options] [filename]\n", program_name);
    printf("\nOptions:\n");
    printf("  -h, --help    Show this help message\n");
    printf("\nArguments:\n");
    printf("  filename      Load BASIC program from file\n");
    printf("\nExamples:\n");
    printf("  %s                    Start with empty program\n", program_name);
    printf("  %s hello.bas          Load hello.bas on startup\n", program_name);
    printf("\nOnce started, use these commands:\n");
    printf("  RUN           Run the current program\n");
    printf("  LIST          List the current program\n");
    printf("  NEW           Clear the current program\n");
    printf("  LOAD <file>   Load a program from file\n");
    printf("  SAVE <file>   Save the current program\n");
    printf("  HELP          Show detailed help\n");
    printf("  EXIT          Exit GuuBasic\n");
}
