#include "vas.h"


uint64_t parse_num(token_t *T)
{
  char *digits = T->src;
  int avail = T->len;
  #define next() (avail--, *digits++)
  #define peek() (*digits)

  uint64_t num = 0;

  if (avail == 0)
    return num;

  if (peek() == '0') {
    next();
    if (!avail)
      return num;

    /* process binary */
    if (peek() == 'b') {
      next();

      while (avail) {
        int ch = next() - '0';
        num <<= 1;
        num += ch & 0x1;
      }

      return num;
    }

    /* process hex */
    if (peek() == 'x' || peek() == 'X') {
      next();

      while (avail) {
        int ch = next();
        if ('a' <= ch && ch <= 'f')
          ch = ch - 'a' + 10;
        else if ('A' <= ch && ch <= 'F')
          ch = ch - 'A' + 10;
        else
          ch -= '0';
        num <<= 4;
        num += ch & 0xF;
      }

      return num;
    }

    /* process octals */
    while (avail) {
      int ch = next() - '0';
      num <<= 3;
      num += ch & 0x7;
    }

    return num;
  }

  /* process decimal */
  while (avail) {
    int ch = next() - '0';
    num *= 10;
    num += ch;
  }

  return num;
}
