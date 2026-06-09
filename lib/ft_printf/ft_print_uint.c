#include "ft_printf.h"

int	ft_print_uint(unsigned int nb)
{
	int	digits;

	digits = 0;
	if (nb >= 10)
	{
		digits += ft_print_uint(nb / 10);
		digits += ft_print_uint(nb % 10);
	}
	else
	{
		ft_putchar(nb + '0');
		digits++;
	}
	return (digits);
}
