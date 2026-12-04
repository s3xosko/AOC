#include <stdio.h>
#include <stdbool.h>
#include "input.h"
#define DEBUG 0

// TODO nefunguje ked nie je za poslednym zaznamom newline

/**
 * @brief Loads the content of a file into a null-terminated string.
 * 
 * @param path The path to the file to be loaded.
 * @return A pointer to the allocated string, or NULL on error.
 */
char* load_file_to_string(const char *path) 
{
    struct stat statbuf = {};
    // system call to get information about the file
    stat(path, &statbuf);
     
    if (DEBUG) {
        printf("%s:%s: Loading file %s with size = %lu bytes\n", __FILE__, __func__,  path, statbuf.st_size);
    }

    // st_size corresponds to pure file content size, so we allocate 1 additional byte to include the string terminating null character to mark the end of the string
    const size_t buffer_size = statbuf.st_size+1;
    void* buffer = malloc(buffer_size);
    if (buffer == NULL) {
        fprintf(stderr, "%s:%s: Memory allocation failed\n", __FILE__, __func__);
        return NULL;
    }
    
    // TODO: checks
    int fd = open(path, O_RDONLY);  
    read(fd, buffer, buffer_size);
    close(fd);

    for (int i = 0; i < buffer_size-1; i++) {
        if (((char*) buffer)[i] == '\0') {
            fprintf(stderr, "%s:%s: File %s contains null character at byte index %d\n", __FILE__, __func__, path, i);
            return NULL;
        }
    }
    // set the last byte of the buffer to null character to ensure proper string termination
    ((char*) buffer)[buffer_size-1] = '\0';
    
    if (DEBUG) {
        printf("%s:%s: File %s loaded successfully\n", __FILE__, __func__, path);
    }
    
    return (char*) buffer;
}

/**
 * @brief Extracts a substring from string from first_index to last_index. Adds '\0' to the end of the substring.
 * 
 * @param string        The original string from which the substring will be extracted.
 * @param first_index   The starting index of the substring (inclusive).
 * @param last_index    The ending index of the substring (inclusive). Must be greater than or equal to first_index.
 * 
 * @return Pointer to the allocated substring, or NULL on error.
 */
char* get_substring(const char* string, int first_index, int last_index) 
{
    size_t length = last_index - first_index + 1;
    char* substring = malloc(sizeof(char) * (length + 1)); // +1 for null terminator
    if (substring == NULL) {
        fprintf(stderr, "%s:%s: Memory allocation failed\n", __FILE__, __func__);
        return NULL;
    }

    for (int i = 0; i < length; i++) {
        substring[i] = string[first_index];
        ++first_index;
    }
    // null terminate the substring
    substring[length] = '\0'; 

    return substring;
}

static bool is_splitter(char c, char splitter) {
    if (splitter == '\0') {
        return isspace(c);
    }
    return c == splitter;
}

/**
 * @brief Splits a string by a specified character.
 * @details 
 * 
 * @param string The null-terminated string to be split.
 * @param splitter The character to split the string by. If splitter is '\0', the function will split by whitespace.
 * @param num_of_substrings Pointer to an unsigned long where the number of substrings will be stored. In case of 0 substrings, the function returns NULL pointer.
 * 
 * @return Pointer to an array of strings, or NULL in case of empty input string or no substrings found or memory allocation failure.
 */
char** split_by_character(char* string, char splitter, size_t* num_of_substrings)
{
    size_t string_length = strlen(string);
    if (DEBUG) printf("%s:%s: Input string length: %lu\n", __FILE__, __func__, string_length);
    if (string_length == 0) goto empty_list;
    
    // COUNT the number of splits
    int i = 1;
    int num_of_splits = 0;
    // special first index handling to avoid indexing out of bounds ([i-1])
    if (!is_splitter(string[0], splitter)) ++num_of_splits;
    while (i != string_length) {
        if (!is_splitter(string[i], splitter) && is_splitter(string[i-1], splitter)) ++num_of_splits;
        ++i;
    }
    if (DEBUG) {
        printf("%s:%s: Number of splits: %d\n", __FILE__, __func__, num_of_splits);
    } 
    if (num_of_splits == 0) goto empty_list;
    *num_of_substrings = num_of_splits;


    // ALLOCATE memory for list of substrings
    char** list = malloc(sizeof(char*) * (num_of_splits));
    if (list == NULL) {
        fprintf(stderr, "%s:%s: Memory allocation failed\n", __FILE__, __func__);
        goto empty_list;
    }
    int list_index = 0;

    // SPLIT the string into substrings
    i = 0;
    int first_index = 0;
    int last_index = 0;
    while (i != string_length) {
        if (is_splitter(string[i], splitter)) {
            if (first_index != last_index) {
                list[list_index] = get_substring(string, first_index, last_index-1);
                ++list_index;
            }
            first_index = i+1;
            last_index = i+1;
        }
        else {
            ++last_index;
        }
        ++i;
    }
    // if the string does not end with a splitter we must add the last substring manually, because the "if" branch inside the while cycle does not run one last time as it should
    if (first_index != last_index) list[list_index] = get_substring(string, first_index, last_index-1);
    if (DEBUG) printf("%s:%s: Last index written = %d (should be number of splits -1)\n", __FILE__, __func__, list_index);
    return list;

    // empty input string || no substring || memory error
    empty_list: 
        *num_of_substrings = 0;
        return NULL;
}


/**
 * @brief Splits a string by a specified substring.
 * 
 * @param string The null-terminated string to be split.
 * @param splitter The null-terminated string to be used as a splitter.
 * @param num_of_substrings Pointer to an size_t where the number of substrings will be stored. 
 * 
 * @return Pointer to an array of strings, or NULL in case of empty input string or no substrings found or memory allocation failure.
 */
char** split_by_substring(char* string, char* splitter, size_t* num_of_substrings)
{
    size_t string_length = strlen(string);
    size_t splitter_length = strlen(splitter);
    if (DEBUG) printf("%s:%s: Input string length: %lu, splitter length: %lu\n", __FILE__, __func__, string_length, splitter_length);
    if (string_length == 0) goto empty_list;

    
    // COUNT the number of splitters contained
    int num_of_splitters = 0;
    char* substring = strstr(string, splitter);
    while (substring != NULL) {
        ++num_of_splitters;
        substring = strstr(substring+splitter_length, splitter);
    }
    if (DEBUG) {
        printf("%s:%s: Number of splitters contained: %d\n", __FILE__, __func__, num_of_splitters);
    } 
    if (num_of_splitters == 0) goto empty_list;


    // we need to add scope because goto cannot jump into variably modified area. Num_of_splitters is a runtime value, not a constant (variable length array VLA)
    // for the security reasons this should not be used because it lives (modifies) the stack and the attacker supply us the variables
    // I leave it here because it is interesting perspective of how can something be done
    {
        unsigned long splitters_indices[num_of_splitters];
        int i = 0;
        substring = strstr(string, splitter);
        while (substring != NULL) {
            splitters_indices[i] = substring - string;
            substring = strstr(substring+splitter_length, splitter);
            ++i;
        }
        if (DEBUG) {
            printf("%s:%s: First splitter indices [FI,LI): [%lu, %lu], last splitter indices [FI,LI): [%lu, %lu]\n", __FILE__, __func__, splitters_indices[0], splitters_indices[0]+splitter_length, 
            splitters_indices[num_of_splitters-1], splitters_indices[num_of_splitters-1]+splitter_length);
        } 


    }
    // *num_of_substrings = num_of_splitters;


    // // ALLOCATE memory for list of substrings
    // char** list = malloc(sizeof(char*) * (num_of_splits));
    // if (list == NULL) {
    //     fprintf(stderr, "%s:%s: Memory allocation failed\n", __FILE__, __func__);
    //     goto empty_list;
    // }
    // int list_index = 0;

    // // SPLIT the string into substrings
    // i = 0;
    // int first_index = 0;
    // int last_index = 0;
    // while (i != string_length) {
    //     if (is_splitter(string[i], splitter)) {
    //         if (first_index != last_index) {
    //             list[list_index] = get_substring(string, first_index, last_index-1);
    //             ++list_index;
    //         }
    //         first_index = i+1;
    //         last_index = i+1;
    //     }
    //     else {
    //         ++last_index;
    //     }
    //     ++i;
    // }
    // // if the string does not end with a splitter we must add the last substring manually, because the "if" branch inside the while cycle does not run one last time as it should
    // if (first_index != last_index) list[list_index] = get_substring(string, first_index, last_index-1);
    // if (DEBUG) printf("%s:%s: Last index written = %d (should be number of splits -1)\n", __FILE__, __func__, list_index);
    // return list;


    // empty input string || no substring || memory error
    empty_list: 
        *num_of_substrings = 0;
        return NULL;

    // return NULL;
}