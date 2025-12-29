#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <signal.h>
#include "../include/hal.h"
#include "../include/basic.h"

/* Global HAL instance */
hal_t *g_hal = NULL;

/* Function prototypes */
static void cleanup_and_exit(int sig);
static void print_usage(const char *program_name);
static int run_program_file(const char *filename);
static int run_interactive_mode(void);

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
    
    int result = 0;
    
    /* Check command line arguments */
    if (argc == 1) {
        /* Interactive mode */
        result = run_interactive_mode();
    } else if (argc == 2) {
        if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
            print_usage(argv[0]);
        } else {
            /* Run program file */
            result = run_program_file(argv[1]);
        }
    } else {
        print_usage(argv[0]);
        result = 1;
    }
    
    /* Cleanup */
    basic_cleanup(&basic_state);
    hal_cleanup(g_hal);
    free(g_hal);
    
    return result;
}

static int run_program_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        return 1;
    }
    
    basic_state_t basic_state;
    basic_init(&basic_state);
    
    char line[1024];
    int line_count = 0;
    
    /* Load program */
    while (fgets(line, sizeof(line), file)) {
        /* Remove newline */
        char *newline = strchr(line, '\n');
        if (newline) *newline = '\0';
        
        if (basic_parse_line(&basic_state, line) == 0) {
            line_count++;
        }
    }
    fclose(file);
    
    if (line_count == 0) {
        fprintf(stderr, "Error: No valid BASIC lines found in '%s'\n", filename);
        basic_cleanup(&basic_state);
        return 1;
    }
    
    /* Run program */
    printf("Running %s (%d lines)...\n", filename, line_count);
    int result = basic_run_program(&basic_state);
    
    if (result < 0) {
        fprintf(stderr, "Runtime error occurred\n");
        basic_cleanup(&basic_state);
        return 1;
    }
    
    basic_cleanup(&basic_state);
    return 0;
}

static int run_interactive_mode(void) {
    basic_state_t basic_state;
    basic_init(&basic_state);
    
    printf("GuuBasic Command-Line Interpreter\n");
    printf("Type BASIC commands or 'EXIT' to quit\n\n");
    
    char line[1024];
    
    while (1) {
        printf("BASIC> ");
        fflush(stdout);
        
        if (!fgets(line, sizeof(line), stdin)) {
            break;
        }
        
        /* Remove newline */
        char *newline = strchr(line, '\n');
        if (newline) *newline = '\0';
        
        /* Skip empty lines */
        if (strlen(line) == 0) continue;
        
        /* Check for exit command */
        if (strcasecmp(line, "EXIT") == 0 || strcasecmp(line, "QUIT") == 0) {
            break;
        }
        
        /* Special commands */
        if (strcasecmp(line, "RUN") == 0) {
            basic_run_program(&basic_state);
            continue;
        }
        
        if (strcasecmp(line, "LIST") == 0) {
            basic_list_program(&basic_state);
            continue;
        }
        
        if (strcasecmp(line, "NEW") == 0) {
            basic_clear_program(&basic_state);
            printf("Program cleared.\n");
            continue;
        }
        
        /* Parse and execute line */
        if (basic_parse_line(&basic_state, line) < 0) {
            printf("Syntax error\n");
        }
    }
    
    basic_cleanup(&basic_state);
    return 0;
}

static void cleanup_and_exit(int sig) {
    if (g_hal) {
        hal_cleanup(g_hal);
        free(g_hal);
    }
    
    if (sig == SIGINT) {
        printf("\nGuuBasic interpreter terminated by user.\n");
    }
    
    exit(0);
}

static void print_usage(const char *program_name) {
    printf("Usage: %s [options] [filename]\n", program_name);
    printf("\nGuuBasic Command-Line Interpreter\n");
    printf("Options:\n");
    printf("  -h, --help    Show this help message\n");
    printf("\nArguments:\n");
    printf("  filename      Run BASIC program from file\n");
    printf("  (no args)     Start interactive mode\n");
    printf("\nExamples:\n");
    printf("  %s                    Start interactive mode\n", program_name);
    printf("  %s hello.bas          Run hello.bas program\n", program_name);
    printf("\nInteractive Commands:\n");
    printf("  RUN           Run the current program\n");
    printf("  LIST          List the current program\n");
    printf("  NEW           Clear the current program\n");
    printf("  EXIT/QUIT     Exit interpreter\n");
}
