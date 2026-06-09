#include "ft_printf.h"

int	ft_print_int(int nb)
{
	int	digits;

	digits = 0;
	if (nb == -2147483648)
	{
		return (ft_print_str("-2147483648"));
	}
	if (nb < 0)
	{
		digits++;
		ft_putchar('-');
		nb = -nb;
	}
	if (nb >= 10)
	{
		digits += ft_print_int(nb / 10);
		digits += ft_print_int(nb % 10);
	}
	else
	{
		ft_putchar(nb + '0');
		digits++;
	}
	return (digits);
}
