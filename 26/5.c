#include <stdio.h>
#include <string.h>
#include "input.c"

// viem ze zacinat ma zmysel akurat s 9
static const char* instructions_example[] = {"9", "*9", "/2", "1->9", "oct", "bksp"};
static const size_t instructions_example_size = 6; 

// zacinat ma zmysel s 9, 5 a 1
static const char* instructions[] = {"9", "*9", "/2", "1->9", "oct", "bksp", "5", "*7", "0->1"};
static const size_t instructions_size = 9; 

// PART 1
static const unsigned int max_instructions = 3;
// the biggest combination I believe that I can get with three instructions is 999, which really helps me because I can now use a list of predefined size of 1000 in which I can store which instructions are makeable on their respective index
static bool cooktime[1000] = {false};

// PART 2
static bool cooktime2[10000] = {false};

// unused :()
void add_number_to_list(unsigned int num, unsigned int** list, size_t* actual_size, size_t* max_size) {
    if (*actual_size == *max_size) {
        // puts("big");
        unsigned int* new_list = malloc(sizeof(*new_list) * *max_size * 2);
        memcpy(new_list, *list, sizeof(unsigned int) * *actual_size);
        free(*list);
        
        *list = new_list;
        *max_size *= 2;
    }

    (*list)[*actual_size] = num;
    ++*actual_size;
}

void assemble_cooktime(unsigned int instruction_index, unsigned long current_value) {
    // stop condition
    if (instruction_index == max_instructions) {
        cooktime[current_value] = true;
        return;
    }

    // iterate over all possible instructions
    unsigned long val = current_value;
    char buffer[32] = {0};
    // buffer lenght
    size_t l = 0;
    for (size_t i = 0; i < instructions_size; ++i) {
        switch (i) {
            // add 9 to screen
            case 0: 
                if (val == 0) {
                    val = 9;
                    break;
                }
                // wauuuuu brasko ked som tuto neinicializoval nulami tak normalne mi to neficalo lebo tam ostal nejaky trash z minuleho volania alebo co
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                l = strlen(buffer);

                buffer[l] = '9';
                val = strtoul(buffer, NULL, 10);
                printf("%lu+9=%lu\n", current_value, val);
                break;
            
            case 1:
                val *= 9;
                printf("%lu*9=%lu\n", current_value, val);
                break;
            case 2:
                val /= 2;
                printf("%lu/2=%lu\n", current_value, val);
                break;
            
            // 1->9
            case 3:
                // break;
                {
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                l = strlen(buffer);

                // create and initialize variable length array
                bool ones[l]; 
                for (size_t i = 0; i < l; ++i) ones[i] = false;
                
                char* pointer_to_one = strstr(buffer, "1");
                while (pointer_to_one != NULL) {
                    // printf("nasiel som 1ku na indexe %lu\n", pointer_to_one - buffer);
                    ones[pointer_to_one - buffer] = true;
                    pointer_to_one = strstr(pointer_to_one + 1, "1");
                    // printf("dalsi pointer na 1ku je na adrese %p\n", pointer_to_one);
                }
                for (size_t i = 0; i < l; ++i) {
                    if (ones[i]) buffer[i] = '9';
                }

                val = strtoul(buffer, NULL, 10);
                printf("%lu change 1 to 9 = %lu\n", current_value, val);
                }
                break;
            
            // oct
            case 4:
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lo", val);
                val = strtoul(buffer, NULL, 10);
                printf("%lu to octal = %lu\n", current_value, val);
                break;
                
            // backspace
            case 5:
                val /= 10;
                break;

            // add 5 to screen
            case 6:
                if (val == 0) {
                    val = 5;
                    break;
                }
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                l = strlen(buffer);

                buffer[l] = '5';
                val = strtoul(buffer, NULL, 10);
                printf("%lu+5=%lu\n", current_value, val);
                break;

            case 7:
                val *= 7;
                printf("%lu*7=%lu\n", current_value, val);
                break;
            
            // 0->1
            case 8:
                // break;
                {
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                size_t l = strlen(buffer);

                // create and initialize variable length array
                bool ones[l]; 
                for (size_t i = 0; i < l; ++i) ones[i] = false;
                
                char* pointer_to_one = strstr(buffer, "0");
                while (pointer_to_one != NULL) {
                    // printf("nasiel som 1ku na indexe %lu\n", pointer_to_one - buffer);
                    ones[pointer_to_one - buffer] = true;
                    pointer_to_one = strstr(pointer_to_one + 1, "0");
                    // printf("dalsi pointer na 1ku je na adrese %p\n", pointer_to_one);
                }
                for (size_t i = 0; i < l; ++i) {
                    if (ones[i]) buffer[i] = '1';
                }

                val = strtoul(buffer, NULL, 10);
                printf("%lu change 0 to 1 = %lu\n", current_value, val);
                }
                break;
        }//endswitch

        assemble_cooktime(instruction_index+1, val);
        val = current_value;
    }
}

void assemble_cooktime2(unsigned long current_value) {
    // stop condition
    if (current_value >= 10000 || cooktime2[current_value]) { 
        return;
    }
    cooktime2[current_value] = true;


    // iterate over all possible instructions
    unsigned long val = current_value;
    char buffer[32] = {0};
    // buffer lenght
    size_t l = 0;
    for (size_t i = 0; i < instructions_size; ++i) {
        switch (i) {
            // add 9 to screen
            case 0: 
                if (val == 0) {
                    val = 9;
                    break;
                }
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                l = strlen(buffer);

                buffer[l] = '9';
                val = strtoul(buffer, NULL, 10);
                printf("%lu+9=%lu\n", current_value, val);
                break;
            
            case 1:
                val *= 9;
                printf("%lu*9=%lu\n", current_value, val);
                break;
            case 2:
                val /= 2;
                printf("%lu/2=%lu\n", current_value, val);
                break;
            
            // 1->9
            case 3:
                // break;
                {
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                l = strlen(buffer);

                // create and initialize variable length array
                bool ones[l]; 
                for (size_t i = 0; i < l; ++i) ones[i] = false;
                
                char* pointer_to_one = strstr(buffer, "1");
                while (pointer_to_one != NULL) {
                    // printf("nasiel som 1ku na indexe %lu\n", pointer_to_one - buffer);
                    ones[pointer_to_one - buffer] = true;
                    pointer_to_one = strstr(pointer_to_one + 1, "1");
                    // printf("dalsi pointer na 1ku je na adrese %p\n", pointer_to_one);
                }
                for (size_t i = 0; i < l; ++i) {
                    if (ones[i]) buffer[i] = '9';
                }

                val = strtoul(buffer, NULL, 10);
                printf("%lu change 1 to 9 = %lu\n", current_value, val);
                }
                break;
            
            // oct
            case 4:
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lo", val);
                val = strtoul(buffer, NULL, 10);
                printf("%lu to octal = %lu\n", current_value, val);
                break;
                
            // backspace
            case 5:
                val /= 10;
                break;

            // add 5 to screen
            case 6:
                if (val == 0) {
                    val = 5;
                    break;
                }
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                l = strlen(buffer);

                buffer[l] = '5';
                val = strtoul(buffer, NULL, 10);
                printf("%lu+5=%lu\n", current_value, val);
                break;

            case 7:
                val *= 7;
                printf("%lu*7=%lu\n", current_value, val);
                break;
            
            // 0->1
            case 8:
                // break;
                {
                for (size_t i = 0; i < 32; ++i) buffer[i] = '\0';
                sprintf(buffer, "%lu", val);
                size_t l = strlen(buffer);

                // create and initialize variable length array
                bool ones[l]; 
                for (size_t i = 0; i < l; ++i) ones[i] = false;
                
                char* pointer_to_one = strstr(buffer, "0");
                while (pointer_to_one != NULL) {
                    // printf("nasiel som 1ku na indexe %lu\n", pointer_to_one - buffer);
                    ones[pointer_to_one - buffer] = true;
                    pointer_to_one = strstr(pointer_to_one + 1, "0");
                    // printf("dalsi pointer na 1ku je na adrese %p\n", pointer_to_one);
                }
                for (size_t i = 0; i < l; ++i) {
                    if (ones[i]) buffer[i] = '1';
                }

                val = strtoul(buffer, NULL, 10);
                printf("%lu change 0 to 1 = %lu\n", current_value, val);
                }
                break;
        }//endswitch

        assemble_cooktime2(val);
        val = current_value;
    }//endfor instruction
}


int main() {
    // PART 1
    unsigned int* list = malloc(sizeof(*list) * 50);
    size_t size = 0;
    size_t max_size = 50;
    
    // assemble_cooktime(1, 9);
    // assemble_cooktime(1, 5);
    // assemble_cooktime(1, 1);
    
    size_t sum = 0;
    for (size_t i = 0; i < 1000; ++i) {
        if (cooktime[i]) {
            printf("%lu\n", i);
            sum += i;
        }
    }
    // 21813 for the first part
    puts("PART1:");
    printf("SUM=%lu\n", sum);
    

    // PART 2
    //assemble_cooktime2(0);
    sum = 0;
    for (size_t i = 0; i < 10000; ++i) {
        if (cooktime2[i]) {
            printf("%lu\n", i);
            sum += i;
        }
    }
    // 41811222 for the second part
    puts("PART2:");
    printf("SUM=%lu\n", sum);

    return 0;
}