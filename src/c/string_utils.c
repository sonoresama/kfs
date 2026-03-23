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
