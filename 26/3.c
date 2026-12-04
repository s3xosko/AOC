#include <stdio.h>
#include <string.h>
#include "input.c"

int main() {
    char* input = load_file_to_string("3_input");
    size_t input_size = strlen(input);
    // printf("Loaded input:\n<%s> with size = %lu.\n", input, input_size);

    size_t size = 0;    
    char** input_split = split_by_character(input, '\0', &size);
    for (int i = 0; i < size; ++i) {
        // puts(input_split[i]);
    }

    // PART 1
    puts("PART1:");
    printf("Number of rows = %lu, number of cols = %lu. Should be the same!\n", size, strlen(input_split[0]));
    /* 
    Taktitu vidim nasledovne - postupne pojdem ickom po celom gride. Ak sa na icku nachadza strom S1:
        - chod do konca riadku:
            -> ak natrafis na strom S2:
                * cekni ci sa v vzdialenosti S2-S1 smerom dole pod S1 nachadza S3 a pod S2 S4. Musis cekovat ci indexujes stale v ramci gridu a nie out of bounds. Ak sa nachadzaju tak pocet stvorcov++.
    Vzhladom k tomu ze vzdy budem cekovat iba smerom doprava a dole tak nebudem mat duplikaty.
    */
    unsigned int num_of_squares = 0;
    unsigned int distance = 0;
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            if (input_split[row][col] == '#') {
                for (int col2 = col+1; col2 < size; col2++) {
                    if (input_split[row][col2] == '#') {
                        distance = col2 - col;
                        // check the bounds 
                        if (row + distance < size) {
                            if (input_split[row+distance][col] == '#' &&
                                input_split[row+distance][col2] == '#') num_of_squares++;
                        }
                    }
                }
            }
        }
    }
    printf("Num of squares = %u.\n", num_of_squares);


    // PART 2
    puts("\n\nPART2:");
    /*
    Pridava sa moznost rotacie. Duplikaty stale nebudem mat lebo budem hladat iba smermi doprava dole a dolava.
    Ale urcite teda bude moznosti viac. Uz mi nestaci ist od stromu iba do konca riadku - to vybavi riadok a stlpec pod stromom. Treba pridat ceknutie celej casti vpravo+pod stromom:
         01234
        0.#...
        1....#
        2.....
        3#....
        4...#.
    Pre strom 01 treba cekovat 12,13,14, 22,23,24 a 32,33,34. 4 riadok uz cekovat nemusis lebo ak by tam daco bolo tak najspodnejsi strom by musel byt out of bounds.
    No a ked najdem v pravej podpolke dalsi strom tak opat uz len ostava spravit indexovu aritmetiku, ceknut ci to je v ramci gridu a ceknut ci tam je strom.
    */
    
    unsigned int num_of_squares_rotated = 0;
    // got segmentation fault when used unsigned int because later I substracted int - unsigned int and when this happens the result is unsigned. So I never achieved negative values, and the if was practically non-existent and I went in indexing out of bounds like crazy. In the previous part it worked because there was int + unsigned int, so I did not need negative values. Keep this in mind for the future assignemnts! I leave the unsigned int distance in the first example so you can see how it was done.
    int distance_r = 0;
    int distance_c = 0;
    bool leftmost_present = false;
    bool bottommost_present = false;
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            if (input_split[row][col] == '#') {
                for (int row2 = row+1; row2 < size-1; row2++) {
                    for (int col2 = col+1; col2 < size; col2++) {
                        if (input_split[row2][col2] == '#') {
                            // for 01 I found tree at 14:
                            // r = 1
                            // c = 3
                            // for this tuple I need trees 30 and 43
                            distance_r = row2 - row;
                            distance_c = col2 - col;
                            // printf("Found tuple of trees at [%d, %d] and [%d, %d], their distances are %d and %d.\n", row, col, row2, col2, distance_r, distance_c);
                            
                            // check the leftmost tree 
                            if (col - distance_r >= 0 && row + distance_c < size) {
                                if (input_split[row + distance_c][col - distance_r] == '#') 
                                    leftmost_present = true;
                            }

                            // check the bottommost tree
                            if (row2 + distance_c < size && col2 - distance_r >= 0) {
                                if (input_split[row2 + distance_c][col2 - distance_r] == '#')
                                    bottommost_present = true;
                            }
    
                            if (leftmost_present && bottommost_present) num_of_squares_rotated++;
                            leftmost_present = false;
                            bottommost_present = false;
                        }
                    }
                }
            }
        }
    }
   
    printf("Num of squares = %u. Num of rotated squares = %u. Sum of straight + rotated = %u.\n", num_of_squares, num_of_squares_rotated, num_of_squares + num_of_squares_rotated);

    return 0;
}