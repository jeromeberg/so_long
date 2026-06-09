#include "ft_printf.h"

int	ft_hex_len(unsigned int hx)
{
	int	len;

	len = 0;
	while (hx != 0)
	{
		len++;
		hx = hx / 16;
	}
	return (len);
}

void	ft_put_hex(unsigned int hx, int uppercase)
{
	if (hx >= 16)
	{
		ft_put_hex(hx / 16, uppercase);
		ft_put_hex(hx % 16, uppercase);
	}
	else
	{
		if (hx < 10)
			ft_putchar((hx + '0'));
		else
		{
			if (uppercase)
				ft_putchar((hx - 10 + 'A'));
			if (!uppercase)
				ft_putchar((hx - 10 + 'a'));
		}
	}
}

int	ft_print_hex(unsigned int hx, int uppercase)
{
	if (hx == 0)
	{
		return (ft_print_char('0'));
	}
	else
	{
		ft_put_hex(hx, uppercase);
	}
	return (ft_hex_len(hx));
}
