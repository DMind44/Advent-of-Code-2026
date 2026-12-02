#include <stdio.h>

#include "bot.h"

#define NUM_ARGS 1

int main(int argc, char *argv[]) {
  if (argc != NUM_ARGS + 1) {
    fprintf(stderr, "Incorrect number of arguments, need %i, received %i\n",
            NUM_ARGS, argc - 1);
    return 1;
  }

  Bot bot;

  FILE *input_file = fopen(argv[1], "r");

  if (input_file == NULL) {
    perror("error opening file");
    return 1;
  }

  // size_t program_length = 0;
  char ch;

  size_t total_dist = 0;

  while ((ch = fgetc(input_file)) != EOF && ch != '\n') {
    total_dist += run(&bot, convert(ch));
  }

  /*
  while ((ch = fgetc(input_file)) != EOF && ch != '\n') {
    program_length++;
  }

  Color program[program_length];

  if (fseek(input_file, 0L, SEEK_SET) != 0) {
    perror("failed to reset file pointer");
  }
  */

  printf("traveled distance %lu\n", total_dist);
  return 0;
}
