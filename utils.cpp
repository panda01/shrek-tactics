#include "utils.h"
#include <stdio.h>
#include <stdlib.h>


void must_init(bool test, const char* description)
{
    if(test) return;

    printf("Failed to initialize %s.\n", description);
    exit(1);
}
