#include <stdio.h>
#include <string.h>
#include "input.c"

int main() {
    char* input = load_file_to_string("2_input");
    size_t input_size = strlen(input);
    printf("Loaded input:\n<%s> with size = %lu.\n", input, input_size);
    
    puts("\n\nPART1:");
    // PART 1


    puts("\n\nPART2:");
    // PART 2

    return 0;
}