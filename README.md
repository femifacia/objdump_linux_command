# objdump_linux_command
A C implementation of the objdump command with the -fs arguments

## Requirements

### Linux
- Make
- gcc
- libc
- libelf-dev

## How to compile ?

At the root of the dir, type:

    make

or if ypu want to force compilation

    make re

## How to execute ?

    ./my_objdump [arg1] [arg2] ... [argn]

for each binary, `my_objdump` will act as the real nm with the standard configs.

If no args are passed to `my_objdump` the command will look for a default ./a.out to read and make the analysis