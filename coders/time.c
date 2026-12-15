/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:33:55 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/15 12:36:01 by xlopez-g         ###   ########.fr       */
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
	long	remaining;

	if (micros <= 0)
		return (0);
	start = time_in_micros(coder);
	while (is_simulation_over(coder->simulation) == 0)
	{
		remaining = micros - (time_in_micros(coder) - start);
		if (remaining <= 0)
			break ;
		if (remaining > 1000)
			usleep(1000);
		else if (remaining > 500)
			usleep(remaining / 2);
		else
			usleep(50);
	}
	return (is_simulation_over(coder->simulation));
}

int	ft_sleep(long ms, t_coder *coder)
{
	int	result;

	result = ft_sleep_in_micros(ms * 1000, coder);
	return (result);
}

int	wait_cooldown(t_dongle *dongle, t_coder *coder)
{
	struct timespec	ts;
	long			absolute_time;

	absolute_time = coder->simulation->initial_time + dongle->last_release
		+ (coder->simulation->data.dongle_cooldown * 1000);
	ts.tv_sec = absolute_time / 1000000;
	ts.tv_nsec = (absolute_time % 1000000) * 1000;
	return (pthread_cond_timedwait(&dongle->dongle_cond,
			&dongle->dongle_mutex, &ts));
}
