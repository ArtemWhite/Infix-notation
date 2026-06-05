#include "utils.h"

#include "calculation.h"
#include "global.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void debug_state()
{
	printf("Operator stack: ");
	for (int i = 0; i <= operator_top; i++)
	{
		printf("%c ", operator_stack[i]);
	}
	printf("\nNumber stack: ");
	for (int i = 0; i <= number_top; i++)
	{
		printf("%d ", number_stack[i]);
	}
	printf("\n");
}

bool process_single_number_with_sign(char *str, int32_t *numberOne)
{
	int32_t number = 0;

	if ((*str == '-' || *str == '+') && *(str + 1) == ' ' && isdigit(*(str + 2)))
	{
		char sign = *str;
		str += 2;

		while (isdigit(*str))
		{
			number = number * 10 + (*str - '0');
			str++;
		}

		if (sign == '-')
		{
			number = -number;
		}

		*numberOne = number;
		return true;
	}

	return false;
}
