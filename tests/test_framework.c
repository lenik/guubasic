#define _GNU_SOURCE
#define _GNU_SOURCE
#include "test_framework.h"

/* Global test state */
hal_t *g_test_hal = NULL;
char g_output_buffer[4096];
int g_output_pos = 0;

/* Test output capture */
void test_display_output(const char *output) {
    if (!output) return;
    
    int len = strlen(output);
    if (g_output_pos + len < sizeof(g_output_buffer) - 1) {
        strcpy(g_output_buffer + g_output_pos, output);
        g_output_pos += len;
    }
}

void reset_output_buffer(void) {
    g_output_buffer[0] = '\0';
    g_output_pos = 0;
}

/* Test framework implementation */
int run_test_case(const test_case_t *test, test_results_t *results) {
    if (!test || !results) return -1;
    
    results->total_tests++;
    
    /* Initialize test environment */
    basic_state_t basic_state;
    if (basic_init(&basic_state) < 0) {
        snprintf(results->last_error, sizeof(results->last_error), 
                "Failed to initialize BASIC state");
        results->failed_tests++;
        return -1;
    }
    
    reset_output_buffer();
    
    /* Parse and run the test program */
    char *program_copy = strdup(test->program);
    char *line = strtok(program_copy, "\n");
    int parse_error = 0;
    
    while (line && !parse_error) {
        if (basic_parse_line(&basic_state, line) < 0) {
            parse_error = 1;
            break;
        }
        line = strtok(NULL, "\n");
    }
    
    free(program_copy);
    
    if (parse_error && !test->should_fail) {
        snprintf(results->last_error, sizeof(results->last_error), 
                "Parse error in test '%s'", test->name);
        basic_cleanup(&basic_state);
        results->failed_tests++;
        return -1;
    }
    
    /* Run the program */
    int run_result = basic_run_program(&basic_state);
    
    if (test->should_fail) {
        if (run_result >= 0) {
            snprintf(results->last_error, sizeof(results->last_error), 
                    "Test '%s' should have failed but succeeded", test->name);
            basic_cleanup(&basic_state);
            results->failed_tests++;
            return -1;
        }
        /* Test passed - it failed as expected */
        basic_cleanup(&basic_state);
        results->passed_tests++;
        return 0;
    }
    
    if (run_result < 0) {
        snprintf(results->last_error, sizeof(results->last_error), 
                "Runtime error in test '%s'", test->name);
        basic_cleanup(&basic_state);
        results->failed_tests++;
        return -1;
    }
    
    /* Compare output */
    if (test->expected_output && !compare_output(test->expected_output, g_output_buffer)) {
        snprintf(results->last_error, sizeof(results->last_error), 
                "Output mismatch in test '%s'\nExpected: '%s'\nActual: '%s'", 
                test->name, test->expected_output, g_output_buffer);
        basic_cleanup(&basic_state);
        results->failed_tests++;
        return -1;
    }
    
    basic_cleanup(&basic_state);
    results->passed_tests++;
    return 0;
}

int run_test_suite(const test_case_t *tests, int test_count, const char *suite_name) {
    if (!tests || test_count <= 0) return -1;
    
    printf("Running test suite: %s\n", suite_name);
    printf("==========================================\n");
    
    test_results_t results = {0};
    
    for (int i = 0; i < test_count; i++) {
        printf("Running test %d/%d: %s... ", i + 1, test_count, tests[i].name);
        fflush(stdout);
        
        if (run_test_case(&tests[i], &results) == 0) {
            printf("PASS\n");
        } else {
            printf("FAIL\n");
            printf("  Error: %s\n", results.last_error);
        }
    }
    
    print_test_results(&results, suite_name);
    return (results.failed_tests == 0) ? 0 : -1;
}

void print_test_results(const test_results_t *results, const char *suite_name) {
    printf("\n==========================================\n");
    printf("Test Results for %s:\n", suite_name);
    printf("Total: %d, Passed: %d, Failed: %d\n", 
           results->total_tests, results->passed_tests, results->failed_tests);
    
    if (results->failed_tests == 0) {
        printf("All tests PASSED!\n");
    } else {
        printf("%d tests FAILED!\n", results->failed_tests);
    }
    printf("==========================================\n\n");
}

int compare_output(const char *expected, const char *actual) {
    if (!expected && !actual) return 1;
    if (!expected || !actual) return 0;
    
    /* Normalize whitespace and compare */
    char *exp_norm = strdup(expected);
    char *act_norm = strdup(actual);
    
    /* Remove trailing whitespace */
    int exp_len = strlen(exp_norm);
    while (exp_len > 0 && (exp_norm[exp_len-1] == ' ' || exp_norm[exp_len-1] == '\n')) {
        exp_norm[--exp_len] = '\0';
    }
    
    int act_len = strlen(act_norm);
    while (act_len > 0 && (act_norm[act_len-1] == ' ' || act_norm[act_len-1] == '\n')) {
        act_norm[--act_len] = '\0';
    }
    
    int result = strcmp(exp_norm, act_norm) == 0;
    
    free(exp_norm);
    free(act_norm);
    
    return result;
}
