/*
** File description:
** print_section
*/

#include "../include/my.h"

void print_hexa(unsigned char *str, uint64_t *addr, int *count_i, int size)
{
    int i = 0;

    printf(" %04lx ", *addr);
        *addr = *addr + 0x10;
        while (*count_i < size  && i < 16) {
            if (i % 4 == 0 && i)
                printf(" ");
            printf("%02x", str[i]);
            i++;
            (*count_i) += 1;
        }
        for (int a = 0; i + a < 16; a++) {
            if ((i + a) % 4 == 0 && (i + a))
                printf(" ");
            printf("  ");
        }
        printf("  ");
}

void print_str(unsigned char *str, int size, uint64_t addr)
{
    int j = 0;
    int count_i = 0;
    int count_j = 0;

    while (count_i < size) {
        print_hexa(str, &addr, &count_i, size);
        while (count_j < size && j < 16) {
            if (str[j] >= 32 && str[j] <= 126)
                printf("%c", str[j]);
            else
                printf(".");
            j++;
            count_j++;
        }
        for (int a = 0; j + a < 16; a++)
            printf(" ");
        printf("\n");
        str += j;
        j = 0;
    }
}

bool check_name(char *str)
{
    char no_symbols[10][20] = {".rela.text", ".bss", ".note.GNU-stack",
            ".rela.eh_frame", ".strtab", ".symtab", ".shstrtab"};

    for (int i = 0; i < 7; i++) {
        if (!strcmp(str, no_symbols[i]))
            return (0);
    }
    return (1);
}

void print_section(void *buff)
{
    Elf64_Ehdr *elf = (Elf64_Ehdr *)buff;
    Elf64_Shdr *section = NULL;
    unsigned char *str = NULL;
    char *strtab = NULL;

    section = buff + elf->e_shoff;
    strtab = buff + section[elf->e_shstrndx].sh_offset;
    printf("\n");
    for (int i = 1; i < elf->e_shnum; i++) {
        if (check_name(strtab + section[i].sh_name)) {
            printf("Contents of section %s:\n", strtab + section[i].sh_name);
            str = (unsigned char *)(buff + section[i].sh_offset);
            print_str(str, section[i].sh_size, section[i].sh_addr);
        }
    }
}