/*
** File description:
** the file containing the core functions of this project
*/

#include "../include/my.h"

void print_arch_next(Elf64_Ehdr *elf)
{
    if (elf->e_machine == EM_PPC64)
        printf(" PowerPC 64 bits");
    if (elf->e_machine == EM_S390)
        printf(" IBM S/390");
    if (elf->e_machine == EM_ARM)
        printf(" Machines de technologie RISC avancées");
    if (elf->e_machine == EM_SH)
        printf(" Renesas SuperH");
    if (elf->e_machine == EM_SPARCV9)
        printf(" SPARC v9 64 bits");
    if (elf->e_machine == EM_IA_64)
        printf(" Intel Itanium");
    if (elf->e_machine == EM_X86_64)
        printf(" i386");
    if (elf->e_machine == EM_VAX)
        printf(" DEC Vax");
    if (elf->e_machine == EM_386)
        printf(" AMD");
    if (elf->e_machine == EM_860)
        printf(" AMD");
}

void print_arch(Elf64_Ehdr *elf)
{
    if (elf->e_machine == EM_M32)
        printf(" AT&T WE 32100");
    if (elf->e_machine == EM_SPARC)
        printf(" Sun Microsystems SPARC");
    if (elf->e_machine == EM_68K)
        printf(" Motorola 68000");
    if (elf->e_machine == EM_88K)
        printf(" Motorola 88000");
    if (elf->e_machine == EM_MIPS)
        printf(" MIPS RS3000");
    if (elf->e_machine == EM_PARISC)
        printf(" HP/PA");
    if (elf->e_machine == EM_SPARC32PLUS)
        printf(" SPARC");
    if (elf->e_machine == EM_PPC)
        printf(" PowerPC");
    print_arch_next(elf);
}

void print_flag(Elf64_Ehdr *elf)
{
    if (elf->e_type == ET_NONE || elf->e_type == ET_CORE) {
        printf("0x%08d:\n", 0);
        printf("\n");
        return;
    } else if (elf->e_type == ET_REL) {
        printf("0x%08d:\n", 11);
        printf("HAS_RELOC, HAS_SYMS\n");
        return;
    }
    if (elf->e_type == ET_EXEC) {
        printf("0x%08d:\n", 112);
        printf("EXEC_P, HAS_SYMS, D_PAGED\n");
        return;
    } else if (elf->e_type == ET_DYN) {
        printf("0x%08d:\n", 150);
        printf("HAS_SYMS, DYNAMIC, D_PAGED\n");
        return;
    }
}

void print_header(char *path, void *buff)
{
    Elf64_Ehdr *elf = (Elf64_Ehdr *)buff;

    printf("     file format ");
    if (elf->e_ident[4] == ELFCLASS64)
        printf("elf64-x86-64\n");
    if (elf->e_ident[4] == ELFCLASS32)
        printf("elf32-x86-32\n");
    printf("architecture:");
    print_arch(elf);
    if (elf->e_ident[4] == ELFCLASS64)
        printf(":x86-64");
    if (elf->e_ident[4] == ELFCLASS32)
        printf(":x86-32");
    printf(", flags ");
    print_flag(elf);
    printf("start address 0x%016lx\n", elf->e_entry);
}

void obj_file(char *path)
{
    struct stat info;
    void *buff = NULL;
    int fd = open(path, O_RDONLY);

    fstat(fd, &info);
    buff = mmap(NULL, info.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    print_header(path, buff);
    print_section(buff);
    close(fd);
}