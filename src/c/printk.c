#include <inc/kernel.h>


int	print_arg(va_list *arg, char c) {
	int count = 0;
	switch (c) {
		case 'd':
			count = put_nbr(va_arg(*arg, int));
			break;
		case 'i':
			count = put_nbr(va_arg(*arg, int));
			break;
		case 's':
			count = put_str(va_arg(*arg, char *));
			break;
		case 'c':
			count = put_char(va_arg(*arg, int));
			break;
		case 'x':
			count = put_nbr_hexa(va_arg(*arg, int), "0123456789abcdef");
			break;
		case 'X':
			count = put_nbr_hexa(va_arg(*arg, int), "0123456789ABCDEF");
			break;
		case 'u':
			count = put_unsigned_nbr(va_arg(*arg, unsigned int));
			break;
		case 'p':
			count = put_adress(va_arg(*arg, void *));
			break;
	}
	return count;
}

int	get_log_level(const char *fmt) {
	if ( fmt[0] == 1 && fmt[1] ) /*Checking if there is the soh character*/
		return fmt[1] - '0';
	else
		return -1;
}

int	printk(const char *fmt, ...) {
	int	count = 0;
	va_list	arg;
	int	i;

	int	log_level = get_log_level(fmt);
	count = 0;
	if (log_level == -1)
		i = 0;
	else if (log_level > CURRENT_LOG_LEVEL)
		return -1;
	else
		i = 2;
	va_start(arg, fmt);
	for(; fmt[i]; i++) {
		if (fmt[i] == '%')
			count += print_arg(&arg, fmt[++i]);
		else
			count += put_char(fmt[i]);
	}
	va_end(arg);
	return count;
}
