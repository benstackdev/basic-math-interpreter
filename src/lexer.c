#include "../include/lexer.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

bool is_number(char c) { return (c >= '0' && c <= '9'); }

long double get_number(char **in) {
  long double n;

  char *in_start = *in;
  bool decimal_seen = (**in == '.');

  while (is_number(**in) || **in == '.') {
    if (**in == '.') {
      if (decimal_seen) {
        // error - fix
        printf("malformed number: too many decimal points\n");
        exit(EXIT_FAILURE);
      }
      decimal_seen = true;
    }

    (*in)++;
  }

  char **end_ptr;
  n = strtold(in_start, end_ptr);
  return n;
}

void tokenize(char *in, Token *tokens) {
  while (*in != '\0') {
    switch (*in) {
    case ' ':
    case '\t':
      break;
    case '+':
      *tokens++ = (Token){ADD, 1};
      break;
    case '-':
      *tokens++ = (Token){SUB, 1};
      break;
    case '*':
      *tokens++ = (Token){MUL, 2};
      break;
    case '/':
      *tokens++ = (Token){DIV, 2};
      break;
    case '(':
      *tokens++ = (Token){LBR, 0};
      break;
    case ')':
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
      *tokens++ = (Token){NUM, get_number(&in)};
      continue;
    default:
      // handle error... unexpected character
      break;
    }

    in++;
  }

  *tokens = (Token){END, -1};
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
  printf("]\n");
}
