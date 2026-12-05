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
int total_mult(struct file_content *file_content_struct, int row_count);

/// Main
int main() {
  char *fileName = "puzzle1.txt";
  struct file_content *file_content_struct = read_file(fileName);

  int rows = count_rows(file_content_struct);

  int total = total_mult(file_content_struct, rows);

  printf("Total mult of the three most repeated numbers: %d\n", total);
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

  struct file_content *file_content_struct = malloc(sizeof(struct file_content));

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

int total_mult(struct file_content *file_content_struct, int row_count) {
  int total = 0;
  for (int i = 0; i < file_content_struct->size; i++) {
    printf("%c", file_content_struct->content[i]);
  }

  struct id *id_array = malloc(row_count * sizeof(struct id));

  char *cursor = file_content_struct->content;
  char *end = cursor + file_content_struct->size;
  int id_count = 0;

  while (cursor < end) {
    char *next;
    long n = strtol(cursor, &next, 10);
    if (next == cursor) {
      cursor++;
      continue;
    }

    int repeat_incremented = 0;

    for (int i = 0; i < id_count && id_count > 0; i++) {
      if (id_array[i].number == (int)n) {
        repeat_incremented = 1;
        id_array[i].repetitions++;
        total += (int)n;
        cursor = next;
        break;
      }
    }

    if (repeat_incremented == 0) {
      id_array[id_count].number = (int)n;
      id_array[id_count].repetitions = 1;
      id_count++;
    }
    cursor = next;
  }

  for (int i = 0; i < id_count; i++) {
    printf("Number: %d, Repetitions: %d\n", id_array[i].number,
           id_array[i].repetitions);
  }

  // least common multiple of the three most repeated numbers
  int first = id_array[0].repetitions, second = id_array[1].repetitions,
      third = id_array[2].repetitions;
  int first_index = 0, second_index = 1, third_index = 2;
  for (int i = 1; i < id_count; i++) {
    if (id_array[i].repetitions < first) {
      third = second;
      third_index = second_index;
      second = first;
      second_index = first_index;
      first = id_array[i].repetitions;
      first_index = i;
    } else if (id_array[i].repetitions < second) {
      third = second;
      third_index = second_index;
      second = id_array[i].repetitions;
      second_index = i;
    } else if (id_array[i].repetitions < third) {
      third = id_array[i].repetitions;
      third_index = i;
    }
  }

  int result = id_array[first_index].number * id_array[second_index].number *
               id_array[third_index].number;
  free(id_array);
  return result;
}
