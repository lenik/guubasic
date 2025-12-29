#define _GNU_SOURCE
#include "test_framework.h"

/* Test cases for GOTO/GOSUB/RETURN keywords */
static const test_case_t goto_tests[] = {
    {
        "goto_simple",
        "10 PRINT \"Start\"\n20 GOTO 40\n30 PRINT \"Skip\"\n40 PRINT \"End\"\n50 END",
        "Start\nEnd\n",
        0
    },
    {
        "goto_backward",
        "10 LET X = 1\n20 PRINT X\n30 LET X = X + 1\n40 IF X <= 3 THEN GOTO 20\n50 END",
        "1\n2\n3\n",
        0
    }
};

static const test_case_t gosub_tests[] = {
    {
        "gosub_return_simple",
        "10 PRINT \"Main\"\n20 GOSUB 100\n30 PRINT \"Back\"\n40 END\n100 PRINT \"Sub\"\n110 RETURN",
        "Main\nSub\nBack\n",
        0
    },
    {
        "gosub_nested",
        "10 GOSUB 100\n20 END\n100 PRINT \"Sub1\"\n110 GOSUB 200\n120 RETURN\n200 PRINT \"Sub2\"\n210 RETURN",
        "Sub1\nSub2\n",
        0
    }
};

int test_goto_keyword(void) {
    return run_test_suite(goto_tests, 
                         sizeof(goto_tests) / sizeof(goto_tests[0]), 
                         "GOTO Keyword Tests");
}

int test_gosub_keyword(void) {
    return run_test_suite(gosub_tests, 
                         sizeof(gosub_tests) / sizeof(gosub_tests[0]), 
                         "GOSUB/RETURN Keyword Tests");
}
