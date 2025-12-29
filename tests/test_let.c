#define _GNU_SOURCE
#include "test_framework.h"

/* Test cases for LET keyword */
static const test_case_t let_tests[] = {
    {
        "let_number_assignment",
        "10 LET X = 42\n20 PRINT X\n30 END",
        "42\n",
        0
    },
    {
        "let_string_assignment",
        "10 LET NAME = \"GuuBasic\"\n20 PRINT NAME\n30 END",
        "GuuBasic\n",
        0
    },
    {
        "let_variable_reassignment",
        "10 LET A = 10\n20 LET A = 20\n30 PRINT A\n40 END",
        "20\n",
        0
    },
    {
        "let_multiple_variables",
        "10 LET X = 5\n20 LET Y = 10\n30 PRINT X, Y\n40 END",
        "5 10\n",
        0
    },
    {
        "let_decimal_number",
        "10 LET PI = 3.14159\n20 PRINT PI\n30 END",
        "3.14159\n",
        0
    },
    {
        "let_zero_assignment",
        "10 LET ZERO = 0\n20 PRINT ZERO\n30 END",
        "0\n",
        0
    },
    {
        "let_negative_number",
        "10 LET NEG = -25\n20 PRINT NEG\n30 END",
        "-25\n",
        0
    }
};

int test_let_keyword(void) {
    return run_test_suite(let_tests, 
                         sizeof(let_tests) / sizeof(let_tests[0]), 
                         "LET Keyword Tests");
}
