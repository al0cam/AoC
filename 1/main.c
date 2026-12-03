#include <stdio.h>
#include <stdlib.h>

struct file_content {
  int size;
  char *content;
};

// function that imports a file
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

int convert_to_int(char *str) {
  int result = 0;
  while (*str) {
    result = result * 10 + (*str - '0');
    str++;
  }
  return result;
}

// function that reads the file content and assigns it to some struct or array
int total_sum(struct file_content *file_content_struct) {
  for(int i = 0; i < file_content_struct->size; i++) {
    printf("%c", file_content_struct->content[i]);
  }
}



int main() {
  char *fileName = "puzzle1.txt";
  struct file_content *file_content_struct = read_file(fileName);

  return 0;
}
