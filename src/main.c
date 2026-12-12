#include "defs.h"
#include "lexer.h"
#include "parser.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

int main(void) {
  char in[MAX_INPUT_LENGTH];
  Token *infix_tokens = calloc(MAX_TOKEN_LENGTH, sizeof(Token));
  Token *postfix_tokens = calloc(MAX_TOKEN_LENGTH, sizeof(Token));
  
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

      // lexer input --> infix_tokens
      tokenize(in, infix_tokens);
      printf("infix:\n");
      print_tokens(infix_tokens);
      
      // parser infix_token --> postfix_tokens (shunting-yard algorithm)
      parse_tokens(infix_tokens, postfix_tokens);
      printf("postfix:\n");
      print_tokens(postfix_tokens);
    }
    printf("\n\n");
  }

  free(infix_tokens);
  free(postfix_tokens);

  return EXIT_SUCCESS;
}
