#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include "error.h"
struct termios original_termios;

void disable_raw_mode()
{
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios) == -1)
  {
    error_handler("original tcsetattr");
  }
}

void enter_raw_mode()
{
  if (tcgetattr(STDIN_FILENO, &original_termios) == -1)
  {
    error_handler("tcgetattr");
  }
  atexit(disable_raw_mode);
  struct termios raw = original_termios;
  raw.c_lflag &= ~(ECHO | ISIG | ICANON | IEXTEN);
  raw.c_iflag &= ~(IXON | ICRNL | ISTRIP | BRKINT);
  raw.c_oflag &= ~(OPOST);
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 1; // 100ms
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
  {
    error_handler("raw tcsetattr");
  }
}
