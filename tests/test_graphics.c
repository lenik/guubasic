#define _GNU_SOURCE
#include "test_framework.h"

/* Test cases for graphics keywords (SCREEN, CLS, PSET, LINE, CIRCLE, LOCATE) */
static const test_case_t graphics_tests[] = {
    {
        "screen_mode_switch",
        "10 SCREEN 0\n20 PRINT \"Text Mode\"\n30 SCREEN 1\n40 PRINT \"Graphics Mode\"\n50 END",
        "Text Mode\nGraphics Mode\n",
        0
    },
    {
        "cls_command",
        "10 PRINT \"Before Clear\"\n20 CLS\n30 PRINT \"After Clear\"\n40 END",
        "After Clear\n",
        0
    },
    {
        "pset_basic",
        "10 SCREEN 1\n20 PSET (100,100),255\n30 PRINT \"Pixel set\"\n40 END",
        "Pixel set\n",
        0
    },
    {
        "line_basic",
        "10 SCREEN 1\n20 LINE (0,0)-(100,100),255\n30 PRINT \"Line drawn\"\n40 END",
        "Line drawn\n",
        0
    },
    {
        "locate_cursor",
        "10 LOCATE 5,10\n20 PRINT \"Positioned text\"\n30 END",
        "Positioned text\n",
        0
    }
};

int test_graphics_keywords(void) {
    return run_test_suite(graphics_tests, 
                         sizeof(graphics_tests) / sizeof(graphics_tests[0]), 
                         "Graphics Keywords Tests");
}
