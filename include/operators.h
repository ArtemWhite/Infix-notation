#ifndef OPERATORS_H
#define OPERATORS_H

#include "calculation.h"

#include <stdint.h>

int priority(char operator);
void process_operator();
int32_t operatorFUN(int32_t left, int32_t right, char operator);

#endif
