#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>

int		ft_formats(va_list args, const char format);
int		ft_printf(const char *format, ...);
int		ft_print_int(int nb);
int		ft_print_str(char *str);
int		ft_print_char(int c);
int		ft_print_hex(unsigned int hx, int upper);
int		ft_print_uint(unsigned int nb);
void	ft_putchar(int c);
void	ft_putstr(char *str);
int		ft_print_ptr(unsigned long ptr);

#endif
