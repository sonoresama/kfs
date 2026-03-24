#include <inc/kernel.h>

/*Util functions in asm that check value in a specific port*/
uint16_t	get_v_buffer_pos() {
	return vga.v_buffer_xpos + vga.v_buffer_ypos * VGA_COLUMNS;
}

uint16_t	get_w_buffer_pos() {
	return vga.window->cursor_xpos + VGA_COLUMNS * (vga.window->cursor_ypos + vga.window->offset);
}

size_t	min(size_t a, size_t b) {
	if (a <= b)
		return (a);
	return (b);
}

size_t	strlen(char* str) {
	size_t	i = 0;
	while (str[i]){
		i++;
	}
	return i;
}

void	write(char *str, size_t len) {
	uint16_t	w_pos = get_w_buffer_pos();
	uint16_t	v_pos = get_v_buffer_pos();
	for (size_t i = 0; i < len; i++) {
		vga.window->w_buffer[w_pos + i] = __vga_entry__(str[i], vga.window->attr);
		//Still ring buffer writing to implement
		if (str[i] == '\n' || str[i] == '\r' || vga.v_buffer_xpos == VGA_COLUMNS - 1 )
			new_line();
		else {
			vga.v_buffer[v_pos + i] = __vga_entry__(str[i], vga.window->attr);
			vga.v_buffer_xpos++;
		}
	}
	cursor_update();
}

void	*memset(void *s, int c, size_t n)
{
	char	*src;
	size_t	i;

	i = 0;
	src = s;
	while (i < n)
	{
		src[i] = c;
		i++;
	}
	return (s);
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

size_t	put_char(char c) {
	if (c == '\t')
		c = ' ';
	write(&c, 1);
	return 1;
}

size_t	put_str(char* str) {
	write(str, strlen(str));
	return strlen(str);
}

size_t	put_nbr(int n)
{
	size_t count = 0;
	if (n == -2147483648)
	{
		put_str("-2147483648");
		return 11;
	}
	if (n < 0)
	{
		n = -n;
		count += put_char('-');
	}
	if (n / 10)
		count += put_nbr(n / 10);
	return put_char(n % 10 + '0') + count;
}

size_t	put_unsigned_nbr(unsigned int nbr)
{
	size_t	count = 0;
	if (nbr / 10)
		count += put_unsigned_nbr(nbr / 10);
	return put_char(nbr % 10 + '0') + count;
}

size_t	put_nbr_hexa(unsigned int n, char *base)
{
	size_t	count = 0;
	if (n / 16)
		count += put_nbr_hexa(n / 16, base);
	return put_char(base[n % 16]) + count;
}

static size_t	put_nbr_hexa_ul(unsigned long n, char *base)
{
	size_t	local_size;

	local_size = 0;
	if (n / 16)
		local_size += put_nbr_hexa_ul(n / 16, base);
	return local_size + put_char(base[n % 16]);
}

size_t	put_adress(void *ptr)
{
	unsigned long	adress;
	size_t			count = 0;

	if (ptr)
	{
		adress = (unsigned long)ptr;
		count += put_str("0x");
		count += put_nbr_hexa_ul(adress, "0123456789abcdef");
	}
	else
		count += put_str("(nil)");
	return count;
}
