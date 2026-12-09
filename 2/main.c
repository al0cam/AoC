#include <stdio.h>
#include <stdlib.h>

struct file_content {
  int size;
  char *content;
};

enum waypoint {
  RED,    // 0
  ORANGE, // 1
  YELLOW, // 2
  GREEN,  // 3
  BLUE,   // 4
  VIOLET, // 5
  WAYPOINT_COUNT
};

static const char WAYPOINT_CHAR[WAYPOINT_COUNT] = {
    [RED] = 'r',   [ORANGE] = 'o', [YELLOW] = 'y',
    [GREEN] = 'g', [BLUE] = 'b',   [VIOLET] = 'v',
};

struct file_content *read_file(char *fileName);
void print_file_content(struct file_content *file_content_struct);
int count_steps(struct file_content *file_content_struct);

int main() {
  // char *fileName = "puzzle_test.txt";
  char *fileName = "puzzle1.txt";
  struct file_content *file_content_struct = read_file(fileName);

  print_file_content(file_content_struct);

  int total = count_steps(file_content_struct);

  print_file_content(file_content_struct);

  printf("Total Steps: %d \n", total);

  free(file_content_struct->content);
  free(file_content_struct);
  return 0;
}

/// Implementations

struct file_content *read_file(char *fileName) {
  FILE *handle;
  int size;
  char *file;

  handle = fopen(fileName, "rb");

  if (!handle) {
    printf("\nNo such response file!");
    exit(1);
  }
  printf("Found response file %s!\n", fileName);

  // get file size
  fseek(handle, 0, SEEK_END);
  size = ftell(handle);
  fseek(handle, 0, SEEK_SET);

  // read content
  file = malloc(size + 1);
  fread(file, size, 1, handle);
  file[size] = '\0';
  fclose(handle);

  struct file_content *file_content_struct =
      malloc(sizeof(struct file_content));

  file_content_struct->size = size;
  file_content_struct->content = file;

  return file_content_struct;
}

void print_file_content(struct file_content *file_content_struct) {
  printf("%s", file_content_struct->content);
}

static int waypoint_from_char(char c) {
  for (int w = 0; w < WAYPOINT_COUNT; w++) {
    if (WAYPOINT_CHAR[w] == c)
      return w;
  }
  return -1; // not a waypoint
}

int count_steps(struct file_content *file_content_struct) {
  enum waypoint current_waypoint = RED;
  int total = 0;

  for (int i = 0; i < file_content_struct->size; i++) {
    int target = waypoint_from_char(file_content_struct->content[i]);
    if (target < 0)
      continue;

    int steps = (target - current_waypoint + WAYPOINT_COUNT) % WAYPOINT_COUNT;
    if (steps == 0)
      steps = WAYPOINT_COUNT; // same colour means a full lap

    total += steps;
    current_waypoint = target;
  }

  return total;
}
