#include <inc/kernel.h>
#include <inc/strings.h>

size_t	strlen(char* str) {
	size_t	i = 0;
	while (str[i]){
		i++;
	}
	return i;
}

char	strcmp(const char *str1, const char *str2)
{
	int	i;

	i = 0;
	while (str1[i] && str1[i] == str2[i])
		i++;
	return (str1[i] - str2[i]);
}

char	strncmp(const char *str1, const char *str2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && str1[i] && str1[i] == str2[i])
		i++;
	if (i == n) {
		if (i == 0)
			return (0);
		return (str1[i - 1] - str2[i - 1]);
	}
	return (str1[i] - str2[i]);
}

char	*to_string(char *output, const uint16_t *buffer, size_t length)
{
	size_t	i;

	i = 0;
	for (; i < length; i++) {
		output[i] = __get_char__(buffer[i]);
	}
	return (output);
}

/**
 * Copy to dst the src with at most dsize bytes.
 * Ensure `\0` at the end of dst.
 * And pad dst with `\0` if buffer too small.
 */
char	*strlcpy(char *dst, const char *src, size_t dsize)
{
	size_t	i;

	i = 0;
	while (i < dsize && src[i])
	{
		dst[i] = src[i];
		i++;
	}
	if (dsize > 0) {
		bzero(dst + i, dsize - i);
		dst[dsize - 1] = 0;
	}
	return (dst);
}

void	*bzero(void *buff, size_t n)
{
	return (memset(buff, 0, n));
}

void	*memset(void *buff, char c, size_t n)
{
	while (n > 0)
		((char *) buff)[--n] = c;
	return (buff);
}

/**
 * The  memmove() function copies n bytes from memory area src to memory area dest.  The memory areas may overlap: copying takes place as though the bytes in src are first copied into a temporary ar‐
 ray that does not overlap src or dest, and the bytes are then copied from the temporary array to dest.
 */
void	*memmove(void *dest, const void *src, size_t n)
{
	if (dest == src)
		return (dest);
	else if (dest < src)
	{
		size_t i = 0;
		while (i < n)
		{
			((char *) dest)[i] = ((char *) src)[i];
			i++;
		}
	}
	else
	{
		while (n > 0)
		{
			--n;
			((char *) dest)[n] = ((char *) src)[n];
		}
	}
	return (dest);
}

uint8_t	isalpha(uint8_t c) {
	return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

uint8_t	toupper(uint8_t c) {
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

uint8_t	isascii(uint8_t c) {
	return c >= 0 && c <= 127;
}
