#include <stdio.h>
#include <string.h>
#include "input.c"

int main() {
    // printf("%c", '\n');
    // return 0;

    char* input = load_file_to_string("1_input");
    printf("%lu = dlzka bufru\n", strlen(input));


    size_t num_of_blocks = 0;
    char** blocks = split_by_character(input, '\0', &num_of_blocks);


    printf("%lu aaa\n", num_of_blocks);
    printf("%ld\n", strtol(blocks[0], NULL, 10));
    printf("%s\n", blocks[num_of_blocks-1]);

    // for (int i = 0; i < *blocks; ++i) {
        // printf("%s", input_blocks[i]);
    // }


    free(input);
    for (int i = 0; i < num_of_blocks; ++i) {
        free(blocks[i]);
    }
    free(blocks);
    return 0;
}