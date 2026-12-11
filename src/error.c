#include "../include/error.h"
#include <stdio.h>
#include <stdlib.h>

void show_error(ERROR_TYPE type, char* message) {
  switch (type) {
    case INPUT:
      fprintf(stderr, "INPUT ERROR: ");
      break;
    case PARSE:
      fprintf(stderr, "PARSE ERROR: ");
      break;
    case EVAL:
      fprintf(stderr, "EVAL ERROR: ");
      break;
  }

  fprintf(stderr, "%s\n", message);
}
