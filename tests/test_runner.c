#define _GNU_SOURCE
#include "test_framework.h"

/* External test functions */
extern int test_print_keyword(void);
extern int test_let_keyword(void);
extern int test_input_keyword(void);
extern int test_if_keyword(void);
extern int test_for_keyword(void);
extern int test_while_keyword(void);
extern int test_goto_keyword(void);
extern int test_gosub_keyword(void);
extern int test_graphics_keywords(void);

/* Global HAL for tests */
hal_t *g_hal = NULL;

/* Test console driver that captures output */
static console_driver_t test_console_driver = {
    .display_output = test_display_output,
    .get_keypress = NULL,
    .clear_screen = NULL,
    .set_cursor_pos = NULL,
    .get_cursor_pos = NULL,
    .set_text_color = NULL
};

int main(int argc, char *argv[]) {
    printf("GuuBasic Comprehensive Test Suite\n");
    printf("=================================\n\n");
    
    /* Initialize test HAL */
    g_hal = malloc(sizeof(hal_t));
    if (!g_hal) {
        fprintf(stderr, "Failed to allocate test HAL\n");
        return 1;
    }
    
    if (hal_initialize(g_hal) < 0) {
        fprintf(stderr, "Failed to initialize test HAL\n");
        free(g_hal);
        return 1;
    }
    
    /* Override console driver for output capture */
    hal_register_console_driver(g_hal, &test_console_driver);
    
    int total_failures = 0;
    
    /* Run all test suites */
    if (argc == 1 || strcmp(argv[1], "print") == 0) {
        total_failures += (test_print_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "let") == 0) {
        total_failures += (test_let_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "input") == 0) {
        total_failures += (test_input_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "if") == 0) {
        total_failures += (test_if_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "for") == 0) {
        total_failures += (test_for_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "while") == 0) {
        total_failures += (test_while_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "goto") == 0) {
        total_failures += (test_goto_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "gosub") == 0) {
        total_failures += (test_gosub_keyword() != 0) ? 1 : 0;
    }
    
    if (argc == 1 || strcmp(argv[1], "graphics") == 0) {
        total_failures += (test_graphics_keywords() != 0) ? 1 : 0;
    }
    
    /* Print overall results */
    printf("=================================\n");
    printf("Overall Test Results:\n");
    if (total_failures == 0) {
        printf("ALL TEST SUITES PASSED!\n");
    } else {
        printf("%d test suite(s) FAILED!\n", total_failures);
    }
    printf("=================================\n");
    
    /* Cleanup */
    hal_cleanup(g_hal);
    free(g_hal);
    
    return (total_failures == 0) ? 0 : 1;
}
