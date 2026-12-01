#include <stdio.h>
#include <string.h>
#include "input.c"



int main() {
    char* input = load_file_to_string("1_input");

    size_t num_of_blocks = 0;
    char** blocks = split_by_character(input, '\0', &num_of_blocks);

    // Print the splits
    // for (int i = 0; i < num_of_blocks; ++i) {
        // printf("<%s>", blocks[i]);
    // }

    // PART 1
    long ids[1000] = {0};
    for (int i = 0; i<num_of_blocks; ++i) {
        ++ids[strtol(blocks[i], NULL, 10)];
    }

    long big1_id, big2_id, big3_id = 0;
    long big1 = 0;
    long big2 = 0;
    long big3 = 0;
    long id_count = 0;
    for (int i = 0; i<1000; ++i) {
        id_count = ids[i];
        if (id_count > big1 || id_count > big2 || id_count > big3) {
            // rewrite the smallest/equal one (equal is needed otherwise if big1==big2 only the big3 will change all the time)
            if (big1 <= big2 && big1 <= big3) {
                big1 = id_count;
                big1_id = i;
            } else if (big2 <= big1 && big2 <= big3) {
                big2 = id_count;
                big2_id = i;
            } else {
                big3 = id_count;
                big3_id = i;
            }
        } 
    }

    printf("\nThe three most used ids are %ld | %ld | %ld.\nTheir multiplication is %ld.\n", big1_id, big2_id, big3_id, big1_id * big2_id * big3_id);


    // PART 2  
    long small1_id, small2_id, small3_id = 0;
    long small1 = 1000;
    long small2 = 1000;
    long small3 = 1000;
    id_count = 0;
    for (int i = 0; i<1000; ++i) {
        id_count = ids[i];
        if (id_count > 0 && (id_count < small1 || id_count < small2 || id_count < small3)) {
            // rewrite the biggest/equal one (equal is needed otherwise if small1==small2 only the small3 will change all the time)
            if (small1 >= small2 && small1 >= small3) {
                small1 = id_count;
                small1_id = i;
            } else if (small2 >= small1 && small2 >= small3) {
                small2 = id_count;
                small2_id = i;
            } else {
                small3 = id_count;
                small3_id = i;
            }
        } 
    }

    printf("\nThe three least used ids are %ld | %ld | %ld.\nTheir multiplication is %ld.\n", small1_id, small2_id, small3_id, small1_id * small2_id * small3_id);




    
    end: free(input);
    for (int i = 0; i < num_of_blocks; ++i) {
        free(blocks[i]);
    }
    free(blocks);
    return 0;
}