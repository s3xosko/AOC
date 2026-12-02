#include <stdio.h>
#include <string.h>
#include "input.c"
#define PATTERN "roygbvroygbv"


int main() {
    char* input = load_file_to_string("2_input");
    size_t length = strlen(input);
    printf("Input = %s. Length = %lu.\n", input, length);


    // PART 1
    int travel_length = 0;
    char current_position[2] = "r";
    int i = 0;
    while (i != length) {
        char* current_pos_in_pattern = strstr(PATTERN, current_position);
        char next_waypoint[2] = {input[i], '\0'};
        // when going from g to g the distance should be 6, not 0, that's why we do current_pos_in_pattern + 1, to find the next occurence of g not the same one on index 0
        char* next_pos_in_pattern = strstr(current_pos_in_pattern+1, next_waypoint);

        travel_length += next_pos_in_pattern - current_pos_in_pattern;
        // printf("Going from %c to %c with distance %lu. Total length traveled = %d.\n", current_position[0], next_waypoint[0], next_pos_in_pattern - current_pos_in_pattern, travel_length);
        current_position[0] = next_waypoint[0];
        ++i;
    }

    printf("\n\nPART1:\nTravel length = %d.\n", travel_length);


    // PART 2 
    puts("\n\nPART2:");
    /* rearrange the input into style r...v...b...g...y...o
        Now the question is if I want to really rearrange the input and run the first part on it or I wanna achieve the result differently?
        I will try to do it differently using the trick:
        I will be pointing into original string and I will use strstr to:
            0. the default starting point is r so 1 is as follows:
            1. find the next closest near occurence of r, repeat until there's none
            2. reset index onto start 
            3. find the next closest near occurecne of v, repeat until there's none
            ...
        Using this I will iter over ALL the characters in input in a correct order without need to count or sort them.
    */
    travel_length = 0;
    const char* rearrangement = "rvbgyo";
    char current_finding[2] = {'r', '\0'}; 
    char* cur_pos_in_input = input;
    for (int rearrangement_i = 0; rearrangement_i < 6;) {
        while (true) {
            cur_pos_in_input = strstr(cur_pos_in_input, current_finding);
            // we hit the end of the input
            if (cur_pos_in_input == NULL) {
                break;
            }

            // move the pointer one character right
            ++cur_pos_in_input;
            // add travel lenght equal to travel from char to the same char
            travel_length += 6;
        }
        // printf("Found all %c, total length = %d.\n", current_finding[0], travel_length);

        // change the character we are looking for and "move" to it
        int length_between_other_chars = 6;
        do {
            current_finding[0] = rearrangement[++rearrangement_i];
            if (rearrangement_i == 6) goto part2end;

            cur_pos_in_input = strstr(input, current_finding);
            --length_between_other_chars;
        } while (cur_pos_in_input == NULL);
        
        travel_length += length_between_other_chars;
        ++cur_pos_in_input;
        
        // printf("Going to look for %c. Current position in input = %lu. Current travel length = %d.\n", current_finding[0], cur_pos_in_input-input, travel_length);
    }

    part2end: printf("Travel length = %d.\n", travel_length);

    return 0;
}