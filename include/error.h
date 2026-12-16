#pragma once

typedef enum ERROR_TYPE {
  NO_ERROR,
  INPUT_ERROR,
  PARSE_ERROR,
  EVAL_ERROR,
  MAX_ERROR
} ERROR_TYPE;

void show_error(ERROR_TYPE type, char *message);
