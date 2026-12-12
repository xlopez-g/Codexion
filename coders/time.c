/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:33:55 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/11 16:37:13 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	time_in_micros(t_coder *coder)
{
	long			time_now;
	long			time_init;
	long			final_time;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	time_init = coder->simulation->initial_time;
	time_now = (tv.tv_sec * 1000000 + tv.tv_usec);
	final_time = time_now - time_init;
	return (final_time);
}

long	time_in_ms(t_coder *coder)
{
	long			time;

	time = time_in_micros(coder) / 1000;
	return (time);
}

int	ft_sleep_in_micros(long micros, t_coder *coder)
{
	long	start;

	if (micros <= 0)
		return (0);
	start = time_in_micros(coder);
	while ((time_in_micros(coder) - start) < micros)
	{
		if (is_simulation_over(coder->simulation) == 0)
			usleep(500);
		else
			return (1);
	}
	return (0);
}

int	ft_sleep(long ms, t_coder *coder)
{
	int	result;

	result = ft_sleep_in_micros(ms * 1000, coder);
	return (result);
}
