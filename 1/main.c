#include <stdio.h>
#include <stdlib.h>


struct file_content {
  int size;
  char *content;
};



// function that imports a file
char* read_file(char* fileName){
  FILE *handle;

  handle = fopen(fileName, "rb");

  if (!handle) {
    printf("\nNo such response file!");
    exit(1);
  }
  printf("Found response file %s!\n", fileName);

  //get file size
  fseek(handle, 0, SEEK_END);
  size = ftell(handle);
  fseek(handle, 0, SEEK_SET);

  //read content
  file = malloc(size);
  fread(file, size, 1, handle);
  fclose(handle);

  return file;
}

int[] convert_chars_to_int_array(char* list){
  for(int i = 0; i < size; i++){}

}


// function that reads the file content and assigns it to some struct or array

int main () {
  char *fileName = "puzzle1.txt";
  read_file(fileName);


  return 0;
}
