#include <stdio.h>
#include <string.h>
#include "input.c"

// 1. const = you cannot change the pointer to another list of strings
// 2. const = you cannot change the inside strings (char*s)  
static const char const COLORS[] = {'r','o','y','g','b','v'};
static const size_t COLORS_SIZE = 6;

static bool extracted_colors[] = {false, false, false, false, false, false};
static size_t num_of_extracted_colors = 0;

static size_t current_barcode_shortest_instruction = 1000;
static size_t current_barcode_num_of_possible_words = 0;


void extract_colors(char* string) {
    // reset globals
    for (size_t i = 0; i < COLORS_SIZE; ++i) {
        extracted_colors[i] = false;
    }
    num_of_extracted_colors = 0;
    
    // set global
    size_t length = strlen(string);
    for (size_t i = 0; i < length; ++i) {
        switch (string[i]) {
            case 'r':
                extracted_colors[0] = true;
                break;
            case 'o':
                extracted_colors[1] = true;
                break;
            case 'y':
                extracted_colors[2] = true;
                break;
            case 'g':
                extracted_colors[3] = true;
                break;
            case 'b':
                extracted_colors[4] = true;
                break;
            case 'v':
                extracted_colors[5] = true;
                break;
            default:
                break;
        }
    }

    size_t num = 0;
    for (size_t i = 0; i < COLORS_SIZE; ++i) {
        if (extracted_colors[i]) ++num;
    }

    // set global
    num_of_extracted_colors = num;
    return;
}

/**
 * @warning assumes that the dest is big enough to handle n*src
 */
void strcpyn(char* dest, char* src, size_t n) {
    size_t src_size = strlen(src);
    for (size_t i = 0; i < n; i + src_size) {
        strcpy(dest + i, src);
    }
}

void get_shortest_instruction_length(char* barcode) {
    // printf("Musim zistit najkratsiu moznu instrukciu z barcodu = %s\n", barcode);
    // strncmp is the freaking way 
    size_t l = strlen(barcode);
    for (size_t num_of_characters = 1; num_of_characters < l; ++num_of_characters) {
        if (l % num_of_characters == 0) {
            size_t new_barcode_size = l / num_of_characters;
            char new_barcode[new_barcode_size];
            // TODO
        }   
    }
    
}

void assemble_barcode(char* barcode, size_t begin_index) {
    size_t l = strlen(barcode);
    // printf("som v assemble_barcode, barcode = %s (l=%lu), begin index = %lu\n", barcode, l, begin_index);

    // stop condition (the whole barcode was read and ? were substituted)
    if (begin_index == l) {
        get_shortest_instruction_length(barcode);
        return;
    }

    // find first ? occurence
    size_t i = begin_index;
    while (barcode[i] != '?') {
        ++i;
        // stop condition (all ? were substituted)
        if (i == l) {
            get_shortest_instruction_length(barcode);
            return;
        }
    }
        
    // replace the ? with possible colors
    for (size_t j = 0; j < COLORS_SIZE; ++j) {
        if (extracted_colors[j]) {
            
            // +1 because strlen did not count the null-terminator, which we need to copy also
            char new_barcode[l+1];
            strcpy(new_barcode, barcode);
            new_barcode[i] = COLORS[j];
            assemble_barcode(new_barcode, i+1);
        }
    }
}

int main() {
    char* input = load_file_to_string("4_input");
    size_t input_size = strlen(input);
    printf("Loaded string with size = %lu.\n", input_size);
    size_t size = 0;    
    char** input_split = split_by_character(input, '\0', &size);
    printf("Num of barcodes = %lu.\n", size);

    // PART 1
    /*  
    How to get the barcode without '?':
        1. Get list of present colors in the barcode. With these colors we wanna replace the ?s, because if we add color that is not present in the barcode, the instruction set will does not have to be the shortest one.
        2. Use recursion to replace all ?s with present colors.

    How to found the shortest repeatable part in the barcode without '?':
        EX = rg rg rg rb
        take first color = r, repeat until the end, 
        if the result is equal to EX, return 1, 
        else add second color and get rg, repeat until the end,
        if the result is equal to EX, return 1,
        else add third color and get rgr, repeatn until the end,
        ...
    
    */
    /*
    Another thought:
        1. Get list of present colors in the barcode.
        2. for i in range(len(barcode))
            - try to generate instruction set with length 1:
                -> use list[0], repeat until the end, 
                    if the result is equal to EX, return 1,
                -> use list[1] ...
            - generate instruction set with length 2:
                -> use list[0]list[0], repeat until the end,
                    if the result is equal to EX, return 1,
                -> use list[0]list[1] ...
        3. note: minimal instruction set length is equal to len(list)

    */
    puts("\n\nPART1:");

    size_t num_of_instructions = 0;
    // iterate over all barcodes
    for (size_t i = 0; i < size; ++i) {
        char* barcode = input_split[i];
        printf("Cekujem barcode %s\n", barcode);
        
        // set globals for this barcode 
        extract_colors(barcode);
        
        // ?s only
        if (num_of_extracted_colors == 0) {
            ++num_of_instructions;
            // continue to next barcode
            continue;
        }

        current_barcode_shortest_instruction = 1000;
        current_barcode_num_of_possible_words = 0;
        // load the length of the shortest possible instruction from barcode into current_barcode_shortest_instruction
        assemble_barcode(barcode, 0);
        printf("Pocet slov co testujem pre tento barcode = %lu\n", current_barcode_num_of_possible_words);
    }

    // PART 2
    // puts("\n\nPART2:");

    return 0;
}