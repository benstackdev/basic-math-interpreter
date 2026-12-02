#include "defs.h"
#include "lexer.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

int main(void) {
  char in[MAX_INPUT_LENGTH];
  Token *tokens = calloc(MAX_TOKEN_LENGTH, sizeof(Token));
  
  printf("BenStack math interpreter\nSupported operations: + - * / ( )\nPress 'q' to quit\n\n");
    
  while (true) {
    printf("> ");
    if (fgets(in, MAX_INPUT_LENGTH, stdin)) {
      // replace \n with \0
      in[strlen(in) - 1] = '\0';

      // quit condition
      if (strcmp(in, "q") == 0 || strcmp(in, "Q") == 0) {
        printf("Quitting...\n\n");
        exit(EXIT_SUCCESS);
      }
      
      tokenize(in, tokens);
      print_tokens(tokens);
    }
  }

  return EXIT_SUCCESS;
}
