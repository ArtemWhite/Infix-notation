#include "calculation.h"

#include "error_record.h"
#include "global.h"
#include "operators.h"
#include "utils.h"

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 500

char operator_stack[MAX_STACK_SIZE];
int operator_top = -1;

int32_t number_stack[MAX_STACK_SIZE];
int number_top = -1;

char forPar[300];
int forPar_top = -1;

int rBracket = 0;
int lBracket = 0;

int32_t calculations(char *str)
{
	int32_t current_num = 0;
	int in_number = 0;
	char minus = '+';

	int32_t numberOne = 0;
	bool onCH = process_single_number_with_sign(str, &numberOne);

	if (onCH)
	{
		return numberOne;
	}
	else
	{
		while (*str)
		{
			if (isspace(*str))
			{
				str++;
				continue;
			}

			if (isdigit(*str))
			{
				current_num = current_num * 10 + (*str - '0');
				in_number = 1;
			}
			else
			{
				int countOFminus = 0;
				char sign = '+';
				if (in_number)
				{
					number_stack[++number_top] = current_num;
					current_num = 0;
					in_number = 0;
				}

				if (*str == '(')
				{
					rBracket++;
					forPar_top++;
					operator_stack[++operator_top] = *str;
					forPar[forPar_top] = '(';
				}
				else if (*str == ')')
				{
					forPar_top++;
					forPar[forPar_top] = ')';
					lBracket++;
					while (operator_top != -1 && operator_stack[operator_top] != '(')
					{
						process_operator();
						// debug_state();
					}

					if (operator_top == -1)
					{
						set_error(ERR_PARSING_ERROR, "Mismatched parentheses.");
						return -1;
					}
					operator_top--;
				}
				else if (*str == '*' && *(str + 1) == '*')
				{
					operator_stack[++operator_top] = 'P';
					*str = 'P';
					*(str + 1) = ' ';
				}
				else if (*str == '*' && *(str - 1) != ' ')
				{
					set_error(ERR_PARSING_ERROR, "Invalid expression.");
					return -1;
				}
				else if (*str == '~')
				{
					operator_stack[++operator_top] = *str;
				}
				else if (*str == '+' && isdigit(*(str + 1)))
				{
					str++;
					continue;
				}
				else if (*str == '-' && isdigit(*(str + 1)))
				{
					str++;
					int32_t number = 0;
					while (isdigit(*str))
					{
						number = number * 10 + (*str - '0');
						str++;
					}
					number_stack[++number_top] = -number;
					current_num = 0;
					in_number = 0;
					continue;
				}
				else if (*str == '*' || *str == '/' || *str == '%' || *str == '^' || *str == '&' || *str == '|' ||
						 *str == '<' || *str == '>' || *str == '-' || *str == '+')
				{
					if (*str == '<' || *str == '>')
					{
						str++;
					}
					if (*(str + 2) == '+' && *str == '+' && *(str + 1) == ' ')
					{
						str += 2;
					}
					else if ((*(str + 2) == '+' && *str == '-') || (*(str + 2) == '-' && *str == '+') && *(str + 1) == ' ')
					{
						str += 2;
						*str = '-';
					}
					else if (*str == '-' && *(str + 2) == '-' && *(str + 1) == ' ')
					{
						str += 2;
						*str = '+';
					}
					while (operator_top != -1 && priority(operator_stack[operator_top]) >= priority(*str))
					{
						process_operator();
						// debug_state();
					}
					operator_stack[++operator_top] = *str;
				}
				else
				{
					set_error(ERR_UNSUPPORTED_OPERATION, "Unsupported character.");
					return -1;
				}
			}

			str++;
		}
	}

	if (in_number)
	{
		number_stack[++number_top] = current_num;
	}

	while (operator_top != -1)
	{
		process_operator();
		// debug_state();
	}

	if (lBracket != rBracket)
	{
		set_error(ERR_PARSING_ERROR, "Mismatched parentheses or missing close parentheses");
		return -1;
	}

	if (number_top != 0)
	{
		set_error(ERR_PARSING_ERROR, "Invalid expression.");
		return -1;
	}

	return number_stack[number_top];
}
