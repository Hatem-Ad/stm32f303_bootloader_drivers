// Host unit tests for AppCheck.c. Run them with: make test
#include <stdio.h>
#include "AppCheck.h"

#define C_GOOD_STACK  C_BL_SRAM_END                      // Top of SRAM
#define C_GOOD_RESET  (C_APP_START_ADDRESS + 0x195UL)    // Thumb address in the app
#define C_ERASED      0xFFFFFFFFUL                       // Erased flash word

typedef struct
{
    const char *name;
    uint32_t    stack;
    uint32_t    reset;
    Boolean_t   expected;
} TestCase_t;

static const TestCase_t tests[] =
{
    { "UT-01 valid image",               C_GOOD_STACK,            C_GOOD_RESET,               TRUE  },
    { "UT-02 lowest valid stack",        C_BL_SRAM_START + 8U,    C_GOOD_RESET,               TRUE  },
    { "UT-03 stack at SRAM start",       C_BL_SRAM_START,         C_GOOD_RESET,               FALSE },
    { "UT-04 stack above SRAM",          C_BL_SRAM_END + 8U,      C_GOOD_RESET,               FALSE },
    { "UT-05 stack not aligned",         C_BL_SRAM_END - 4U,      C_GOOD_RESET,               FALSE },
    { "UT-06 stack outside SRAM",        0x30000000UL,            C_GOOD_RESET,               FALSE },
    { "UT-07 first valid reset address", C_GOOD_STACK,            C_APP_START_ADDRESS + 1U,   TRUE  },
    { "UT-08 last valid reset address",  C_GOOD_STACK,            C_APP_END_ADDRESS,          TRUE  },
    { "UT-09 reset in the bootloader",   C_GOOD_STACK,            C_APP_START_ADDRESS - 1U,   FALSE },
    { "UT-10 reset above the flash",     C_GOOD_STACK,            C_APP_END_ADDRESS + 2U,     FALSE },
    { "UT-11 Thumb bit missing",         C_GOOD_STACK,            C_GOOD_RESET - 1U,          FALSE },
    { "UT-12 erased flash",              C_ERASED,                C_ERASED,                   FALSE },
    { "UT-13 all zeros",                 0U,                      0U,                         FALSE }
};

int main(void)
{
    const unsigned total = sizeof(tests) / sizeof(tests[0]);
    unsigned failed = 0U;
    unsigned i;

    for (i = 0U; i < total; i++)
    {
        Boolean_t result = AppCheck_VectorsAreValid(tests[i].stack, tests[i].reset);
        if (result != tests[i].expected) { failed++; }
        printf("%s  %s\n", (result == tests[i].expected) ? "PASS" : "FAIL", tests[i].name);
    }

    printf("%u tests, %u failed\n", total, failed);
    return (failed == 0U) ? 0 : 1;
}
