#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "levenshtein.h"

static char** read_words(const char* filename, int* word_count) {
  // First read entire file content
  FILE* file = fopen(filename, "r");
  if (!file) {
    fprintf(stderr, "Could not open file: %s\n", filename);
    exit(1);
  }

  // Get file size
  fseek(file, 0, SEEK_END);
  long file_size = ftell(file);
  fseek(file, 0, SEEK_SET);

  // Read entire file into buffer
  char* content = malloc(file_size + 1);
  fread(content, 1, file_size, file);
  content[file_size] = '\0';
  fclose(file);

  // Count words (space separated)
  int capacity = 100;
  char** words = malloc(capacity * sizeof(char*));
  *word_count = 0;

  // Split on lines
  char* word = strtok(content, "\n");
  while (word != NULL) {
    if (*word_count == capacity) {
      capacity *= 2;
      words = realloc(words, capacity * sizeof(char*));
    }
    words[*word_count] = strdup(word);
    (*word_count)++;
    word = strtok(NULL, "\n");
  }

  free(content);
  return words;
}


int main(int argc, char** argv) {
 if(argc != 2) return 1;
 int n=0; char** words=read_words(argv[1],&n);
 distances_result_t* r=distances(words,n); unsigned long sum=0;
 for(int i=0;i<r->count;i++) sum+=(unsigned long)r->distances[i];
 printf("%lu\n",sum);
 free(r->distances); free(r);
 for(int i=0;i<n;i++) free(words[i]);
 free(words);
 return 0;
}
