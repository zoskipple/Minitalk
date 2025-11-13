/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiramos- <wiramos-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:49:05 by wiramos-          #+#    #+#             */
/*   Updated: 2025/11/13 15:49:50 by wiramos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdarg.h>
#include <unistd.h>

// --- Funções Auxiliares (Helpers) ---

// 1. Imprime caractere e retorna 1 (count)
static int	ft_putchr_pf(char c)
{
	write(1, &c, 1);
	return (1);
}

// 2. Imprime string e retorna o tamanho
static int	ft_putstr_pf(char *s)
{
	int	len;

	if (!s)
		s = "(null)";
	len = 0;
	while (s[len])
	{
		write(1, &s[len], 1);
		len++;
	}
	return (len);
}

// 3. Imprime números decimais (d, i)
static int	ft_putnbr_pf(int n)
{
	int	count;

	count = 0;
	if (n == -2147483648)
		return (ft_putstr_pf("-2147483648"));
	if (n < 0)
	{
		count += ft_putchr_pf('-');
		n = -n;
	}
	if (n >= 10)
		count += ft_putnbr_pf(n / 10);
	count += ft_putchr_pf(n % 10 + '0');
	return (count);
}

// 4. Imprime números sem sinal (u)
static int	ft_putunbr_pf(unsigned int n)
{
	int	count;

	count = 0;
	if (n >= 10)
		count += ft_putunbr_pf(n / 10);
	count += ft_putchr_pf(n % 10 + '0');
	return (count);
}

// 5. Função base para conversão de ponteiro e hexadecimal (REQUER IMPLEMENTAÇÃO DE BASE)
static int	ft_puthex_base(unsigned long long n, int is_upper)
{
	int		count;
	char	*base;

	count = 0;
	if (is_upper)
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	if (n >= 16)
		count += ft_puthex_base(n / 16, is_upper);
	count += ft_putchr_pf(base[n % 16]);
	return (count);
}

// 6. Imprime ponteiro (em hexadecimal)
static int	ft_putptr_pf(unsigned long long ptr)
{
	int	count;

	count = 0;
	count += ft_putstr_pf("0x");
	count += ft_puthex_base(ptr, 0); // Sempre minúsculo
	return (count);
}

// 7. Imprime hexadecimal (x, X)
static int	ft_puthex_pf(unsigned int n, int is_upper)
{
	return (ft_puthex_base(n, is_upper));
}


// --- Lógica Principal ---

static int	ft_format_spec(char spec, va_list args)
{
	if (spec == 'c')
		return (ft_putchr_pf(va_arg(args, int)));
	else if (spec == 's')
		return (ft_putstr_pf(va_arg(args, char *)));
	else if (spec == 'p')
		return (ft_putptr_pf(va_arg(args, unsigned long long)));
	else if (spec == 'd' || spec == 'i')
		return (ft_putnbr_pf(va_arg(args, int)));
	else if (spec == 'u')
		return (ft_putunbr_pf(va_arg(args, unsigned int)));
	else if (spec == 'x')
		return (ft_puthex_pf(va_arg(args, unsigned int), 0));
	else if (spec == 'X')
		return (ft_puthex_pf(va_arg(args, unsigned int), 1));
	else if (spec == '%')
		return (ft_putchr_pf('%'));
	return (0);
}

// Implementação da função ft_printf
int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		count;

	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			count += ft_format_spec(format[i], args);
		}
		else
		{
			write(1, &format[i], 1);
			count++;
		}
		i++;
	}
	va_end(args);
	return (count);
}