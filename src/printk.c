#include <inc/kernel.h>
#include <stdarg.h>
#include <stdio.h>

#define	KERN_SOH			"\001"
#define	KERN_EMERGE			"0"
#define	KERN_ALERT			"1"
#define	KERN_CRIT			"2"
#define	KERN_ERR			"3"
#define	KERN_WARNING		"4"
#define	KERN_NOTICE			"5"
#define	KERN_INFO			"6"
#define	KERN_DEFAULT		""
#define	KERN_CONT			"c"
/*#define	KERN_DEBUG		"7"*/

#define pr_fmt(fmt) 		fmt
#define pr_emerg(fmt, ...)	printk(KERN_EMERGE pr_fmt(fmt), ##__VA_ARGS_)
#define pr_alert(fmt, ...)	printk(KERN_ALERT pr_fmt(fmt), ##__VA_ARGS_)
#define pr_crit(fmt, ...)	printk(KERN_CRIT pr_fmt(fmt), ##__VA_ARGS_)
#define pr_err(fmt, ...)	printk(KERN_ERR pr_fmt(fmt), ##__VA_ARGS_)
#define pr_warn(fmt, ...)	printk(KERN_WARNING pr_fmt(fmt), ##__VA_ARGS_)
#define pr_notice(fmt, ...)	printk(KERN_NOTICE pr_fmt(fmt), ##__VA_ARGS_)
#define pr_info(fmt, ...)	printk(KERN_INFO pr_fmt(fmt), ##__VA_ARGS_)
#define pr_cont(fmt, ...)	printk(KERN_CONT pr_fmt(fmt), ##__VA_ARGS_)

#define LOG_LEVEL			4

int	printk(const char *fmt, ...) {
	va_list	arg;

	va_start(arg, fmt);
	for(int i = 0; fmt[i]; i++) {
		if (fmt[i] == 'o')
			printf("%s", va_arg(arg, char *));
	}
	va_end(arg);
	printf("\n");
	return 0;
}

int	main(void) {
	printf("%s\n", TEST "coucou");
}
