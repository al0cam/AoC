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
int count_waypoints(struct file_content *file_content_struct, int *remaining);
int count_steps(int *remaining, int total_remaining);

int main() {
  // char *fileName = "puzzle_test.txt";
  char *fileName = "puzzle1.txt";
  struct file_content *file_content_struct = read_file(fileName);

  print_file_content(file_content_struct);

  int remaining[WAYPOINT_COUNT] = {0};
  int total_remaining = count_waypoints(file_content_struct, remaining);

  for (int i = 0; i < WAYPOINT_COUNT; i++) {

    printf("%c  %d\n", WAYPOINT_CHAR[i], remaining[i]);
  }
  printf("total remaining: %d\n", total_remaining);

  int total = count_steps(remaining, total_remaining);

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

int count_steps(int *remaining, int total_remaining) {
  enum waypoint current_waypoint = RED;
  int total = 0;

  while (total_remaining > 0) {
    total += remaining[current_waypoint] * 6;
    total_remaining -= remaining[current_waypoint];
    remaining[current_waypoint] = 0;

    if (total_remaining > 0) {
      current_waypoint = (current_waypoint + 5) % WAYPOINT_COUNT;
      total--;
    }
  }

  return total;
}

int count_waypoints(struct file_content *file_content_struct, int *remaining) {
  int total_remaining = 0;

  for (int i = 0; i < file_content_struct->size; i++) {
    int w = waypoint_from_char(file_content_struct->content[i]);
    if (w < 0)
      continue;
    remaining[w]++;
    total_remaining++;
  }

  return total_remaining;
}
