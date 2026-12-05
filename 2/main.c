#include <stdio.h>
#include <stdlib.h>

struct file_content {
  int size;
  char *content;
};

struct file_content *read_file(char *fileName);

int main() {
  char *fileName = "puzzle1.txt";
  struct file_content *file_content_struct = read_file(fileName);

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
