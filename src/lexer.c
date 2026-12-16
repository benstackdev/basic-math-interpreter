#include "lexer.h"
#include "error.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

bool is_number(char c) { return (c >= '0' && c <= '9'); }

bool is_operator_token(Token t) {
  return (t.type == ADD || t.type == SUB || t.type == MUL || t.type == DIV);
}

ERROR_TYPE get_number(char **in, long double *num) {
  char *in_start = *in;
  bool decimal_seen = (**in == '.');

  while (is_number(**in) || **in == '.') {
    if (**in == '.') {
      if (decimal_seen) {
        show_error(INPUT_ERROR, "Malformed number: too many decimal points\n");
        return INPUT_ERROR;
      }
      decimal_seen = true;
    }

    (*in)++;
  }

  char **end_ptr = NULL;
  *num = strtold(in_start, end_ptr);

  return NO_ERROR;
}

ERROR_TYPE tokenize(char *in, Token *tokens) {
  // cut any left whitespace
  while (*in == ' ' || *in == '\t')
    in++;

  char *start = in;

  while (*in != '\0') {
    ERROR_TYPE err;
    long double num;

    switch (*in) {
      case ' ':
      case '\t':
        break;
      case '+':
        if (is_operator_token(*(tokens - 1))) {
          show_error(INPUT_ERROR, "Malformed input - two operators next to each other");
          return INPUT_ERROR;
        }
        *tokens++ = (Token){ADD, 1};
        break;
      case '-':
        if (in == start || is_operator_token(*(tokens - 1)) || (tokens - 1)->type == LBR) {
          *tokens++ = (Token){UMI, 3};  
        } else {
          *tokens++ = (Token){SUB, 1};
        }
        
        break;
      case '*':
        if (is_operator_token(*(tokens - 1))) {
          show_error(INPUT_ERROR, "Malformed input - two operators next to each other");
          return INPUT_ERROR;
        }
        *tokens++ = (Token){MUL, 2};
        break;
      case '/':
        if (is_operator_token(*(tokens - 1))) {
          show_error(INPUT_ERROR, "Malformed input - two operators next to each other");
          return INPUT_ERROR;
        }
        *tokens++ = (Token){DIV, 2};
        break;
      case '(':
        *tokens++ = (Token){LBR, 0};
        break;
      case ')':
        if (is_operator_token(*(tokens - 1))) {
          show_error(INPUT_ERROR, "Malformed input - two operators next to each other");
          return INPUT_ERROR;
        }
        *tokens++ = (Token){RBR, 0};
        break;
      case '0':
      case '1':
      case '2':
      case '3':
      case '4':
      case '5':
      case '6':
      case '7':
      case '8':
      case '9':
      case '.':
        if ((err = get_number(&in, &num)) != NO_ERROR) {
          return err;
        }
        *tokens++ = (Token){NUM, num};
        continue;
      default:
        show_error(INPUT_ERROR, "Invalid input");
        return INPUT_ERROR;
    }

    in++;
  }

  *tokens = (Token){END, -1};

  return NO_ERROR;
}

void print_tokens(Token *tokens) {
  printf("[ ");
  while (tokens->type != END) {
    switch (tokens->type) {
    case NUM:
      printf("(NUM, %Lf) ", tokens->value);
      break;
    case ADD:
      printf("(ADD) ");
      break;
    case SUB:
      printf("(SUB) ");
      break;
    case MUL:
      printf("(MUL) ");
      break;
    case DIV:
      printf("(DIV) ");
      break;
    case UMI:
      printf("(UMI) ");
      break;
    case LBR:
      printf("(LBR) ");
      break;
    case RBR:
      printf("(RBR) ");
      break;
    default:
      printf("(UNKNOWN) ");
      break;
    }

    tokens++;
  }
  printf(" (END) ]\n");
}
