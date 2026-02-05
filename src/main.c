#include <stdio.h>
#include <unistd.h>
#include <ctype.h>
#include "terminal.h"
#include "error.h"
int main()
{
  enter_raw_mode();

  while (1)
  {
    char c = '\0';
    if (read(STDIN_FILENO, &c, 1) == -1)
    {
      error_handler("read error");
    }
    if (iscntrl(c))
    {
      printf("%d\n", c);
    }
    else
    {
      printf("%d ('%c')\r\n", c, c);
    }

    if (c == 'q')
      break;
  }
  return 0;
}
