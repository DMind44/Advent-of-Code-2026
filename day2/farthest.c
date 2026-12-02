#include <stdio.h>

#include "bot.h"

#define NUM_ARGS 1

Color find_next_inst(Color current, size_t *instructions, size_t inst_count) {
  for (int i = inst_count - 1; i >= 0; --i) {
    Color candidate = (current + i) % inst_count;
    if (instructions[candidate] > 0) {
      return candidate;
    }
  }
  return 0;
}

int main(int argc, char *argv[]) {
  if (argc != NUM_ARGS + 1) {
    fprintf(stderr, "Incorrect number of arguments, need %i, received %i\n",
            NUM_ARGS, argc - 1);
    return 1;
  }

  FILE *input_file = fopen(argv[1], "r");

  if (input_file == NULL) {
    perror("error opening file");
    return 1;
  }

  // size_t program_length = 0;
  char ch;

  size_t total_dist = 0;

  size_t instructions[6] = {0};

  size_t total_inst = 0;

  while ((ch = fgetc(input_file)) != EOF && ch != '\n') {
    instructions[convert(ch)] += 1;
    total_inst += 1;
  }

  Color current_instruction = RED;

  while (total_inst > 0) {
    total_dist += 6 * instructions[current_instruction];
    total_inst -= instructions[current_instruction];
    instructions[current_instruction] = 0;
    if (total_inst == 0)
      break;
    Color next = find_next_inst(current_instruction, instructions, 6);
    total_dist += get_distance(current_instruction, next);
    instructions[next] -= 1;
    total_inst -= 1;
    current_instruction = next;
  }

  /*
  while ((ch = fgetc(input_file)) != EOF && ch != '\n') { program_length++;
  }

  Color program[program_length];

  if (fseek(input_file, 0L, SEEK_SET) != 0) {
    perror("failed to reset file pointer");
  }
  */

  printf("traveled distance %lu\n", total_dist);
  return 0;
}
