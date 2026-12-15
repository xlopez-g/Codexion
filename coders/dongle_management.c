/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:38:19 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/15 12:22:26 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	release_dongle(t_dongle *dongle, t_coder *coder)
{
	long	time;

	pthread_mutex_lock(&dongle->dongle_mutex);
	time = time_in_micros(coder);
	dongle->available = 1;
	dongle->last_release = time;
	pthread_cond_broadcast(&dongle->dongle_cond);
	pthread_mutex_unlock(&dongle->dongle_mutex);
}

int	release_dongles(t_coder *coder)
{
	release_dongle(coder->left_dongle, coder);
	release_dongle(coder->right_dongle, coder);
	return (0);
}

void	dongle_on_hand(t_dongle *dongle, t_coder *coder)
{
	pop_first(dongle->wait_queue);
	dongle->available = 0;
	pthread_mutex_unlock(&dongle->dongle_mutex);
	print_status(coder, "has taken a dongle");
}

int	take_dongle(t_dongle *dongle, t_coder *coder)
{
	long	left_time;

	pthread_mutex_lock(&dongle->dongle_mutex);
	heap_push(dongle->wait_queue, node_to_queue(coder));
	while (is_simulation_over(coder->simulation) == 0)
	{
		while ((is_simulation_over(coder->simulation) == 0
				&& (dongle->available == 0
					|| (heap_first(dongle->wait_queue).id != coder->coder_id))))
			pthread_cond_wait(&dongle->dongle_cond, &dongle->dongle_mutex);
		if (is_simulation_over(coder->simulation) == 1)
			break ;
		left_time = coder->simulation->data.dongle_cooldown * 1000
			- (time_in_micros(coder) - dongle->last_release);
		if (left_time <= 0
			&& heap_first(dongle->wait_queue).id == coder->coder_id)
			break ;
		wait_cooldown(dongle, coder);
	}
	if (is_simulation_over(coder->simulation) == 1)
		return (pthread_mutex_unlock(&dongle->dongle_mutex), 1);
	dongle_on_hand(dongle, coder);
	return (0);
}

int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	if (coder->coder_id % 2 == 0)
	{
		first = coder->left_dongle;
		second = coder->right_dongle;
	}
	else
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	if (take_dongle(first, coder) == 1)
		return (1);
	if (take_dongle(second, coder) == 1)
	{
		release_dongle(first, coder);
		return (1);
	}
	return (0);
}
