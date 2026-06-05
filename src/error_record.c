#include "error_record.h"

static const char *error_messages[] = {
	"Unsupported operation",
	"Calculation error (e.g., division by zero, negative power, etc.)",
	"Parsing error (e.g., mismatched brackets, missing operands)",
	"Unknown error"
};

Error current_error = { ERR_UNKNOWN_ERROR, "No error" };

void set_error(ErrorCode code, const char *message)
{
	current_error.code = code;
	current_error.message = message;
}

const char *get_error_message(ErrorCode code)
{
	if (code < 1 || code > 4)
	{
		return "Invalid error code";
	}
	return error_messages[code];
}
