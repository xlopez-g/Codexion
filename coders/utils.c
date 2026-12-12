/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 12:09:00 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/11 19:30:39 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <limits.h>

int	checknbr_str(char *str)
{
	int	counter;

	counter = 0;
	while (str[counter] == ' ' || (str[counter] > 8 && str[counter] < 14))
		counter++;
	if (str[counter] == '-' || str[counter] == '\0')
		return (0);
	while (str[counter] != '\0')
	{
		if (str[counter] < '0' || str[counter] > '9')
			return (0);
		counter++;
	}
	return (1);
}

static int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

long	ft_atol(const char *nptr)
{
	long int	number;
	int			counter;
	int			sign;

	counter = 0;
	number = 0;
	sign = 1;
	while (nptr[counter] == ' ' || (nptr[counter] > 8 && nptr[counter] < 14))
		counter++;
	if (nptr[counter] == '-')
	{
		sign = -1;
		counter++;
	}
	while (ft_isdigit(nptr[counter]) == 1)
	{
		if (number > (LONG_MAX - (nptr[counter] - '0')) / 10)
			return (-1);
		number = number * 10 + nptr[counter] - '0';
		counter++;
	}
	if (nptr[counter] != '\0')
		return (-1);
	number = number * sign;
	return (number);
}
