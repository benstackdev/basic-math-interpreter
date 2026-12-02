#pragma once

typedef enum ERROR_TYPE { INPUT, PARSE, EVAL } ERROR_TYPE;

void show_error(ERROR_TYPE type, char *message);
