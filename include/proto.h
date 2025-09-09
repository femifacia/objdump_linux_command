/*
** proto.h
** File description:
** the header file that countains function's prototype
*/

#ifndef CHECK_PROTO
    #define CHECK_PROTO 5
#include "libra.h"
void print_section(void *buff);
void obj_file(char *path);
int get_size_file(char *path);
void my_putstr(char const *str);
void my_putchar(char c);
int my_strlen(char const *str);
void my_put_nbr(int nbr);
int my_getnbr(char const *str);
int raising(int nbr, int n);
char *put_nbr_str(int nbr);
int my_array_len(char **array);
bool my_strcmp(char *str1, char *str2);
char *my_strdup(char *str);
char *my_strconcat(char *str1, char *str2);
char *get_file_content(char *path);
int count_char(char *str, char c);
void free_array(void **array);
char *my_strdup_char(char *str, char c);
char **cut_str_array(char *str, char c);
#endif
