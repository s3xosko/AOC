#include <stdlib.h> //malloc, free...
#include <ctype.h> //isspace()
#include <unistd.h> //read, close...
#include <sys/stat.h> //stat
#include <fcntl.h> //open, O_RDONLY

char* load_file_to_string(const char *path);
char* get_substring(const char* string, int first_index, int last_index);
static bool is_splitter(char c, char splitter);
char** split_by_character(char* string, char splitter, size_t* num_of_substrings);
char** split_by_substring(char* string, char* splitter, size_t* num_of_substrings);