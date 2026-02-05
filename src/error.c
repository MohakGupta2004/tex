#include <stdio.h>
#include <stdlib.h>

void error_handler(const char *s)
{
  perror(s);
  exit(1);
}
