#include "operators.h"

#include "calculation.h"
#include "error_record.h"
#include "global.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int priority(char operator)
{
	if (operator== '~')
	{
		return 1;
	}
	else if (operator== '|')
	{
		return 2;
	}
	else if (operator== '&')
	{
		return 3;
	}
	if (operator== '^')
	{
		return 4;
	}
	else if (operator== '>' || operator== '<')
	{
		return 5;
	}
	else if (operator== '+' || operator== '-')
	{
		return 6;
	}
	else if (operator== '*' || operator== '/' || operator== '%')
	{
		return 7;
	}
	else if (operator== 'P')
	{
		return 8;
	}
	else if (operator== '(' || operator== ')')
	{
		return 0;
	}
	return -1;
}

void process_operator()
{
	if (operator_top == -1 && number_top == -1)
	{
		set_error(ERR_OPERATOR_STACK_UNDERFLOW, "Operator stack underflow.");
		return;
	}
	char operator= operator_stack[operator_top--];
	if (operator== '~')
	{
		if (number_top < 0)
		{
			set_error(ERR_INSUFFICIENT_OPERANDS, "Insufficient operands for '~'.");
			return;
		}
		int32_t number = number_stack[number_top--];
		number_stack[++number_top] = ~number;
	}
	else
	{
		int32_t right = number_stack[number_top--];
		int32_t left = number_stack[number_top--];
		number_stack[++number_top] = operatorFUN(left, right, operator);
	}
}

int32_t operatorFUN(int32_t left, int32_t right, char operator)
{
	if (operator== '+')
	{
		return left + right;
	}
	else if (operator== '-')
	{
		return left - right;
	}
	else if (operator== '*')
	{
		return left * right;
	}
	else if (operator== '/')
	{
		if (right == 0)
		{
			set_error(ERR_DIVISION_BY_ZERO, "Division by zero.");
			return 0;
		}
		if (left == INT_MIN && right == -1)
		{
			set_error(ERR_UNDEFINED_BEHAVIOR, "Undefined behavior for INT_MIN / -1.");
			return 0;
		}
		return left / right;
	}
	else if (operator== '%')
	{
		if (right == 0)
		{
			set_error(ERR_DIVISION_BY_ZERO, "Modulo by zero.");
			return 0;
		}
		if (left == INT_MIN && right == -1)
		{
			set_error(ERR_UNDEFINED_BEHAVIOR, "Undefined behavior for INT_MIN % -1.");
			return 0;
		}
		return left % right;
	}
	else if (operator== '<')
	{
		if (right >= 32 || right < 0)
		{
			set_error(ERR_INVALID_SHIFT_VALUE, "Invalid bit shift value. Shift count must be less than 32.");
			return 0;
		}
		return left << right;
	}
	else if (operator== '>')
	{
		if (right < 0 || right >= 32)
		{
			set_error(ERR_INVALID_SHIFT_VALUE, "Invalid shift value.");
			return 0;
		}
		return left >> right;
	}
	else if (operator== '&')
	{
		return left & right;
	}
	else if (operator== '^')
	{
		return left ^ right;
	}
	else if (operator== '|')
	{
		return left | right;
	}
	else if (operator== 'P')
	{
		if (right < 0)
		{
			set_error(ERR_NEGATIVE_EXPONENT, "Negative exponentiation.");
			return 0;
		}
		if (left < 0 && forPar[forPar_top] == ')')
		{
			int32_t result = 1;

			for (int i = 0; i < right; i++)
			{
				result *= left;
			}
			return result;
		}
		else if (left < 0)
		{
			int32_t result = 1;
			for (int i = 0; i < right; i++)
			{
				result *= left;
			}
			if (right % 2 == 0)
			{
				return -result;
			}
			else
			{
				return result;
			}
		}
		else
		{
			int32_t result = 1;
			for (int i = 0; i < right; i++)
			{
				result *= left;
			}
			return result;
		}
	}
	else if (operator!= ')' && operator!= '(' && operator!= '\0')
	{
		set_error(ERR_UNSUPPORTED_OPERATION, "Unsupported operator.");
		return 0;
	}
	return 0;
}
