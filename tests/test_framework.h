#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/basic.h"
#include "../include/hal.h"

/* Test framework structures */
typedef struct {
    const char *name;
    const char *program;
    const char *expected_output;
    int should_fail;
} test_case_t;

typedef struct {
    int total_tests;
    int passed_tests;
    int failed_tests;
    char last_error[256];
} test_results_t;

/* Test framework functions */
int run_test_case(const test_case_t *test, test_results_t *results);
int run_test_suite(const test_case_t *tests, int test_count, const char *suite_name);
void print_test_results(const test_results_t *results, const char *suite_name);

/* Test utilities */
char* capture_output(basic_state_t *state, const char *program);
int compare_output(const char *expected, const char *actual);

/* Global test state */
extern hal_t *g_test_hal;
extern char g_output_buffer[4096];
extern int g_output_pos;

/* Test output capture functions */
void test_display_output(const char *output);
void reset_output_buffer(void);

#endif /* TEST_FRAMEWORK_H */
