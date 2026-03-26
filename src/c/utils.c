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
	/*Window buffer overflow check -- Still ring buffer writing to implement*/
	if (vga.v_buffer_ypos >= VGA_ROWS - 1 
			&& vga.window->max_offset >= (WINDOW_BUFFER_SIZE / VGA_COLUMNS) - VGA_ROWS
			&& vga.window->max_offset == vga.window->offset)
		return;

	for (size_t i = 0; i < len; i++) {
		vga.window->w_buffer[w_pos + i] = __vga_entry__(str[i], vga.window->attr);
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

bool	is_ascii(int c)
{
	if (c >= 0 && c <= 127)
		return (true);
	return (false);
}

bool	is_digit(int c)
{
	if ('0' <= c && c <= '9')
		return (true);
	return (false);
}

bool	is_whitespace(int c) {
	if ((c >= 8 && c <= 13) || c == ' ')
		return true;
	return false;
}

uint32_t	atoi(const char *nptr)
{
	uint32_t	neg;
	uint32_t	resultat;

	resultat = 0;
	neg = 1;
	while (is_whitespace(*nptr))
		nptr++;
	if (*nptr == '-')
	{
		neg = -1;
		nptr++;
	}
	else if (*nptr == '+')
		nptr++;
	while (is_digit(*nptr) && *nptr)
	{
			//Should probably check for overflow and return 0 if so
		resultat = resultat * 10 + *nptr - '0';
		nptr++;
	}
	if (*nptr)
		return (0);
	return (resultat * neg);
}

void	print_stack(char	*args) {
	int	arg_size = -1;
	int	i;
	for (i = 0; args[i]; i++) {
		if (is_whitespace(args[i])) {
			arg_size = ( arg_size  == -1 ) ? i : arg_size;
		}
		else if(arg_size != -1){
			printk("Too many arguments\n");
			return;
		}
	}
	if (arg_size == -1){
		if (i == 0) {
			printk("Please give stack depth as argument\n");
			return;
		}
		else
			arg_size = i;
	}
	args[arg_size] = 0;
	for (size_t i = 0; i < atoi(args); i++) {
		printk("(%p): %x [%i]\n", &i + i, (uint32_t)*(&i + i), (uint32_t)*(&i + i));
	}
}

multiboot_memory_map_t	*get_mem_available(multiboot_info_t *multiboot) {
    uint32_t i;
	multiboot_memory_map_t* result;
    for(i = 0; i < (uint32_t)multiboot->mmap_length;
        i += sizeof(multiboot_memory_map_t))
    {
        multiboot_memory_map_t* mmmt =
            (multiboot_memory_map_t*) (multiboot->mmap_addr + i);

        /*printk("Start Addr :  %p\nLength : %x\nSize: %x\nType: %d\n\n", mmmt->addr_low, mmmt->len_low, mmmt->size, mmmt->type);*/
        if(mmmt->type == MULTIBOOT_MEMORY_AVAILABLE) {
			if (!mmmt->addr_low)
				continue;
			result = mmmt;
        }
    }
	return result;
}
