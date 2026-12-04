#include <stdio.h>
#include <stdlib.h>

struct file_content {
  int size;
  char *content;
};

struct id {
  short repetitions;
  int number;
};

/// Definitions

// function that imports a file
struct file_content *read_file(char *fileName);
int convert_to_int(char *str);
int count_rows(struct file_content *file_content_struct);
int total_sum(struct file_content *file_content_struct, int row_count);

/// Main
int main() {
  char *fileName = "puzzle1.txt";
  struct file_content *file_content_struct = read_file(fileName);

  int rows = count_rows(file_content_struct);

  int total = total_sum(file_content_struct, rows);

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
  file = malloc(size);
  fread(file, size, 1, handle);
  fclose(handle);

  struct file_content *file_content_struct = malloc(size);

  file_content_struct->size = size;
  file_content_struct->content = file;

  return file_content_struct;
}

int count_rows(struct file_content *file_content_struct) {
  int row_count = 0;
  for (int i = 0; i < file_content_struct->size; i++) {
    if (file_content_struct->content[i] == '\n')
      row_count++;
  }
  return row_count;
}

int total_sum(struct file_content *file_content_struct, int row_count) {
  int total = 0;
  for (int i = 0; i < file_content_struct->size; i++) {
    printf("%c", file_content_struct->content[i]);
  }

  struct id *id_array = malloc(row_count * sizeof(struct id));

  char *cursor = file_content_struct->content;
  char *end = cursor + file_content_struct->size;
  int id_count = 0;

  while (cursor < end) {

  }

  return total;
}
