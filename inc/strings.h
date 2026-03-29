#ifndef STRINGS_H
# define STRINGS_H

# include <stddef.h>
# include <stdint.h>

// string_utils.c
char	    *strlcpy(char *dst, const char *src, size_t dsize);
char		*to_string(char *output, const uint16_t *buffer, size_t length);
char		strcmp(const char *str1, const char *str2);
char		strncmp(const char *str1, const char *str2, size_t n);
uint8_t		isalpha(uint8_t c);
uint8_t		toupper(uint8_t c);
uint8_t		isascii(uint8_t c);

void	    *bzero(void *buff, size_t n);
void	    *memset(void *buff, char c, size_t n);
void	    *memmove(void *dest, const void *src, size_t n);

size_t		strlen(char* str);

#endif // STRINGS_H