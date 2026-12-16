/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:38:19 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 15:42:10 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	try_acquire_the_second(t_dongle *first, t_dongle *second, t_coder *coder)
{
	long	waiting_time;

	pthread_mutex_lock(&second->dongle_mutex);
	if (second->available == 1
		&& heap_first(second->wait_queue).id == coder->coder_id)
	{
		waiting_time = cooldown_left(second, coder);
		if (waiting_time <= 0)
		{
			pair_on_hand(first, second, coder);
			return (1);
		}
		pthread_mutex_unlock(&second->dongle_mutex);
		pthread_mutex_unlock(&first->dongle_mutex);
		ft_sleep_in_micros(waiting_time, coder);
		return (0);
	}
	pthread_mutex_unlock(&first->dongle_mutex);
	wait_until_head(second, coder);
	pthread_mutex_unlock(&second->dongle_mutex);
	return (0);
}

void	sleeping_for_the_first(t_dongle *dongle,
	t_coder *coder, long waiting_time)
{
	pthread_mutex_unlock(&dongle->dongle_mutex);
	ft_sleep_in_micros(waiting_time, coder);
}

int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;
	long		waiting_time;

	if (coder->left_dongle == coder->right_dongle)
		return (1);
	select_dongles(coder, &first, &second);
	queue_both_dongles(first, second, coder);
	while (is_simulation_over(coder->simulation) == 0)
	{
		pthread_mutex_lock(&first->dongle_mutex);
		if (wait_until_head(first, coder) == 1)
		{
			pthread_mutex_unlock(&first->dongle_mutex);
			break ;
		}
		waiting_time = cooldown_left(first, coder);
		if (waiting_time > 0)
			sleeping_for_the_first(first, coder, waiting_time);
		else if (try_acquire_the_second(first, second, coder) == 1)
			return (0);
	}
	remove_both_from_queue(first, second, coder);
	return (1);
}
