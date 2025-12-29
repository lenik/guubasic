#define _GNU_SOURCE
#include "test_framework.h"

/* Test cases for control flow keywords (IF/THEN/ELSE, FOR/TO/NEXT, WHILE/WEND) */
static const test_case_t if_tests[] = {
    {
        "if_then_true",
        "10 LET X = 5\n20 IF X = 5 THEN PRINT \"True\"\n30 END",
        "True\n",
        0
    },
    {
        "if_then_false",
        "10 LET X = 3\n20 IF X = 5 THEN PRINT \"True\"\n30 PRINT \"Done\"\n40 END",
        "Done\n",
        0
    },
    {
        "if_then_else_true",
        "10 LET X = 10\n20 IF X > 5 THEN PRINT \"Big\" ELSE PRINT \"Small\"\n30 END",
        "Big\n",
        0
    },
    {
        "if_then_else_false",
        "10 LET X = 2\n20 IF X > 5 THEN PRINT \"Big\" ELSE PRINT \"Small\"\n30 END",
        "Small\n",
        0
    }
};

static const test_case_t for_tests[] = {
    {
        "for_to_next_simple",
        "10 FOR I = 1 TO 3\n20 PRINT I\n30 NEXT I\n40 END",
        "1\n2\n3\n",
        0
    },
    {
        "for_to_next_step",
        "10 FOR I = 0 TO 10 STEP 2\n20 PRINT I\n30 NEXT I\n40 END",
        "0\n2\n4\n6\n8\n10\n",
        0
    },
    {
        "for_to_next_nested",
        "10 FOR I = 1 TO 2\n20 FOR J = 1 TO 2\n30 PRINT I; J\n40 NEXT J\n50 NEXT I\n60 END",
        "11\n12\n21\n22\n",
        0
    }
};

static const test_case_t while_tests[] = {
    {
        "while_wend_simple",
        "10 LET X = 1\n20 WHILE X <= 3\n30 PRINT X\n40 LET X = X + 1\n50 WEND\n60 END",
        "1\n2\n3\n",
        0
    },
    {
        "while_wend_false_condition",
        "10 LET X = 10\n20 WHILE X < 5\n30 PRINT X\n40 WEND\n50 PRINT \"Done\"\n60 END",
        "Done\n",
        0
    }
};

int test_if_keyword(void) {
    return run_test_suite(if_tests, 
                         sizeof(if_tests) / sizeof(if_tests[0]), 
                         "IF/THEN/ELSE Keyword Tests");
}

int test_for_keyword(void) {
    return run_test_suite(for_tests, 
                         sizeof(for_tests) / sizeof(for_tests[0]), 
                         "FOR/TO/NEXT Keyword Tests");
}

int test_while_keyword(void) {
    return run_test_suite(while_tests, 
                         sizeof(while_tests) / sizeof(while_tests[0]), 
                         "WHILE/WEND Keyword Tests");
}
