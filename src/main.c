#include "calculation.h"
#include "error_record.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		fprintf(stderr, "Error: Invalid number of arguments. Usage <expression>\n");
		return ERR_UNKNOWN_ERROR;
	}

	char *expression = argv[1];

	int32_t answer = calculations(expression);

	if (current_error.code != ERR_UNKNOWN_ERROR)
	{
		fprintf(stderr, "Error %d: %s\n", current_error.code, current_error.message);
		return current_error.code;
	}

	printf("%d\n", answer);

	return 0;
}
