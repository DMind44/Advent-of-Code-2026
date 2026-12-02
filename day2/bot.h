#ifndef INCLUDEbot
#define INCLUDEbot

#include <stddef.h>

typedef enum { RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET } Color;

typedef struct {
  Color current_color;
} Bot;

static inline size_t get_distance(Color current, Color next) {
  size_t dist = 0;
  if (current >= next) {
    dist = 6 - (current - next);
  } else {
    dist = next - current;
  }
  return dist;
}

static inline size_t run(Bot *bot, Color c) {
  size_t dist = 0;

  if (bot->current_color >= c) {
    dist = 6 - (bot->current_color - c);
  } else {
    dist = c - bot->current_color;
  }

  bot->current_color = c;
  return dist;
}

static inline Color convert(char ch) {
  switch (ch) {
  case 'r':
    return RED;
  case 'o':
    return ORANGE;
  case 'y':
    return YELLOW;
  case 'g':
    return GREEN;
  case 'b':
    return BLUE;
  case 'v':
    return VIOLET;
  default:
    return RED;
  }
}

#endif
