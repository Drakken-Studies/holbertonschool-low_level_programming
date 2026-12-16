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
 *
 * create_file - function that creates a file and writes text to it.
 *
 * append_text_to_file - function that appends text to a file.
 */

int _putchar(char c);
ssize_t read_textfile(const char *filename, size_t letters);
int create_file(const char *filename, char *text_content);
int append_text_to_file(const char *filename, char *text_content);

#endif
