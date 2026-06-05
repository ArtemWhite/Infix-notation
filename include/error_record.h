#ifndef ERROR_RECORD_H
#define ERROR_RECORD_H

typedef enum
{
	ERR_UNSUPPORTED_OPERATION = 1,
	ERR_CALCULATION_ERROR = 2,
	ERR_OPERATOR_STACK_UNDERFLOW = 2,
	ERR_DIVISION_BY_ZERO = 2,
	ERR_UNDEFINED_BEHAVIOR = 2,
	ERR_INVALID_SHIFT_VALUE = 2,
	ERR_NEGATIVE_EXPONENT = 2,
	ERR_PARSING_ERROR = 3,
	ERR_INSUFFICIENT_OPERANDS = 3,
	ERR_UNKNOWN_ERROR = 4
} ErrorCode;

typedef struct
{
	ErrorCode code;
	const char *message;
} Error;

extern Error current_error;

void set_error(ErrorCode code, const char *message);

const char *get_error_message(ErrorCode code);

#endif
