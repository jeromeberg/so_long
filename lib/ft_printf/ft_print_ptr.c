#include "ft_printf.h"

int	ft_ptr_len(uintptr_t ptr)
{
	int	len;

	len = 0;
	while (ptr != 0)
	{
		len++;
		ptr = ptr / 16;
	}
	return (len);
}

void	ft_putptr(uintptr_t ptr)
{
	if (ptr >= 16)
	{
		ft_putptr(ptr / 16);
		ft_putptr(ptr % 16);
	}
	else
	{
		if (ptr < 10)
			ft_putchar((ptr + '0'));
		else
			ft_putchar((ptr - 10 + 'a'));
	}
}

int	ft_print_ptr(unsigned long ptr)
{
	int	out;

	out = 0;
	if (ptr)
	{
		out = ft_print_str("0x");
		ft_putptr(ptr);
		out += ft_ptr_len(ptr);
	}
	else
	{
		return (ft_print_str("(nil)"));
	}
	return (out);
}
