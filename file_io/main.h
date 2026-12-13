#ifndef MAIN_H
#define MAIN_H

#include <fcntl.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

/*
 * _putchar - function that writes a character to stdout.
 *
 * read_textfile - function that reads and prints a text file.
 */

int _putchar(char c);
ssize_t read_textfile(const char *filename, size_t letters);

#endif
