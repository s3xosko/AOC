#include <stdio.h>
#include <stdbool.h>
#include "input.h"
#define DEBUG 1

/*
 Reads the content of a file into a dynamically allocated string, terminates with null character.
 Returns a pointer to the allocated string, or NULL on error.
 */
char* load_file_to_string(const char *path) 
{
    struct stat statbuf = {};
    // system call to get information about the file
    stat(path, &statbuf);
     
    if (DEBUG) {
        printf("%s:%s: Loading file %s with size = %lu bytes\n", __FILE__, __func__,  path, statbuf.st_size);
    }

    // st_size corresponds to pure file content size, so we reserve 1 additional byte to include the string terminating null character to mark the end of the string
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
 * @brief Extracts a substring from first_index to last_index.
 * @param string The original string from which the substring will be extracted.
 * @param first_index   The starting index of the substring (inclusive).
 * @param last_index    The ending index of the substring (inclusive). Must be greater than or equal to first_index.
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
 * @param string The string to be split.
 * @param splitter The character to split the string by. If splitter is '\0', the function will split by whitespace.
 * @param num_of_substrings Pointer to an integer where the number of substrings will be stored. In case of 0 substrings, the function returns NULL pointer.
 * 
 * @return Pointer to an array of strings, or NULL.
 * @warning The caller is responsible for freeing the memory allocated for the returned array of strings and the strings themselves.
 */
char** split_by_character(char* string, char splitter, size_t* num_of_substrings)
{
    size_t string_length = strlen(string);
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
        printf("Number of splits: %d\n", num_of_splits);
    } 
    if (num_of_splits == 0) goto empty_list;


    char** list = malloc(sizeof(char*) * (num_of_splits));
    if (list == NULL) {
        fprintf(stderr, "%s:%s: Memory allocation failed\n", __FILE__, __func__);
        goto empty_list;
    }
    *num_of_substrings = num_of_splits;
    int list_index = 0;

    // SPLIT the string
    i = 0;
    while (is_splitter(string[i], splitter) && i < string_length) ++i;
    int first_index = i;
    int last_index = i;
    while (i != string_length) {
        // printf("Cykel, FI-%d, LI-%d, INDEX-%d\n", first_index, last_index, i);
        if (is_splitter(string[i], splitter)) {
            if (first_index != last_index) {
                list[list_index] = get_substring(string, first_index, last_index-1);
                ++list_index;
                // printf("In da rozondenie, FI-%d, LI-%d, INDEX-%d\n", first_index, last_index, i);
            }
            first_index = i+1;
            last_index = i+1;
        }
        else {
            ++last_index;
        }
        ++i;
    }
    return list;

    empty_list: 
        *num_of_substrings = 0;
        return NULL;
}