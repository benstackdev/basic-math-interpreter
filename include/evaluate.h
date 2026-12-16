#pragma once

#include "error.h"
#include "lexer.h"

ERROR_TYPE evaluate_tokens(Token *tokens, long double *res);
