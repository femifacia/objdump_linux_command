/*
** File description:
** main
*/

#include "../include/my.h"

bool check_buff(void *buff)
{
    char *str = NULL;
    Elf64_Ehdr *elf = NULL;

    if (buff == MAP_FAILED)
        return (1);
    str = (char *)buff;
    if (str[0] != ELFMAG0)
        return (1);
    if (str[1] != ELFMAG1)
        return (1);
    if (str[2] != ELFMAG2)
        return (1);
    if (str[3] != ELFMAG3)
        return (1);
    elf = (Elf64_Ehdr *)buff;
    return (0);
}

int print_title(char *path, bool state, Elf64_Ehdr *elf, Elf64_Shdr *section)
{
    struct stat info;
    void *buff = NULL;
    int fd = open(path, O_RDONLY);

    if (fd == -1) {
        printf("objdump: '%s': No such file\n", path);
        return (84);
    }
    fstat(fd, &info);
    buff = mmap(NULL, info.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (check_buff(buff)) {
        printf("objdump: %s: file format not recognized\n", path);
        close(fd);
        return (84);
    }
    close(fd);
    return (0);
}

int launch_obj(char **argv, int ac)
{
    int ret = 0;
    bool final = 0;

    for (int i = 1; i < ac; i++) {
        if (print_title(argv[i], 1, NULL, NULL)) {
            ret = 84;
            final = 1;
        } else {
            printf("\n%s:", argv[i]);
            obj_file(argv[i]);
            final = 0;
        }
    }
    return (ret);
}

int main(int argc, char **argv)
{
    char *al[3] = {argv[0], "a.out", NULL};

    if (argc < 2)
        return (launch_obj(al, 2));
    return (launch_obj(argv, argc));
}