# basic-math-interpreter
Basic math interpreter in C to evaluate simple arithmetic expressions with a few operators listed below:

Operator precedence order (highest to lowest):
- Unary \-
- ( )
- \* /
- \+ \-
 
A few simple examples:
```
> 3 + 4 * 5
> result: 23
> (3 + 4) * 5
> result: 34
> -4 - (3 - -2)
> result: -9
> 1 + 2 * 5 / 4
> result: 3.5
```

This project also uses the header-only testing framework `snow.h` which can be found here: https://github.com/mortie/snow
