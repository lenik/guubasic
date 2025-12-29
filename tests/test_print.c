#define _GNU_SOURCE
#include "test_framework.h"

/* Test cases for PRINT keyword */
static const test_case_t print_tests[] = {
    {
        "print_simple_string",
        "10 PRINT \"Hello World\"\n20 END",
        "Hello World\n",
        0
    },
    {
        "print_number",
        "10 PRINT 42\n20 END",
        "42\n",
        0
    },
    {
        "print_multiple_items",
        "10 PRINT \"Number:\", 123\n20 END",
        "Number: 123\n",
        0
    },
    {
        "print_variable_string",
        "10 LET A = \"Test\"\n20 PRINT A\n30 END",
        "Test\n",
        0
    },
    {
        "print_variable_number",
        "10 LET X = 99\n20 PRINT X\n30 END",
        "99\n",
        0
    },
    {
        "print_empty",
        "10 PRINT\n20 END",
        "\n",
        0
    },
    {
        "print_concatenation",
        "10 PRINT \"Hello \"; \"World\"\n20 END",
        "Hello World\n",
        0
    }
};

int test_print_keyword(void) {
    return run_test_suite(print_tests, 
                         sizeof(print_tests) / sizeof(print_tests[0]), 
                         "PRINT Keyword Tests");
}
