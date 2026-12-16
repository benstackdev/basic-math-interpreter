#include "../include/error.h"
#include <stdio.h>
#include <stdlib.h>

void show_error(ERROR_TYPE type, char* message) {
  if (type < NO_ERROR || type >= MAX_ERROR) {
    fprintf(stderr, "Unknown error type\n");
    exit(EXIT_FAILURE);
  }
    
  const char *err_prefix[] = { "", "INPUT ERROR: ", "PARSE ERROR: ", "EVAL ERROR: " };
  fprintf(stderr, "%s%s\n", err_prefix[type], message);   
}
