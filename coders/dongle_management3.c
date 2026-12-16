/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_management3.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:33:30 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 15:35:24 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	select_dongles(t_coder *coder, t_dongle **first, t_dongle **second)
{
	if (coder->left_dongle->dongle_id < coder->right_dongle->dongle_id)
	{
		*first = coder->left_dongle;
		*second = coder->right_dongle;
	}
	else
	{
		*first = coder->right_dongle;
		*second = coder->left_dongle;
	}
}

long	cooldown_left(t_dongle *dongle, t_coder *coder)
{
	long	result;

	result = coder->simulation->data.dongle_cooldown * 1000
		- (time_in_micros(coder) - dongle->last_release);
	return (result);
}

int	wait_until_head(t_dongle *dongle, t_coder *coder)
{
	while (is_simulation_over(coder->simulation) == 0
		&& (dongle->available == 0
			|| heap_first(dongle->wait_queue).id != coder->coder_id))
		pthread_cond_wait(&dongle->dongle_cond, &dongle->dongle_mutex);
	return (is_simulation_over(coder->simulation));
}

void	pair_on_hand(t_dongle *first, t_dongle *second, t_coder *coder)
{
	pop_first(first->wait_queue);
	pop_first(second->wait_queue);
	first->available = 0;
	second->available = 0;
	pthread_mutex_unlock(&second->dongle_mutex);
	pthread_mutex_unlock(&first->dongle_mutex);
	print_status(coder, "has taken a dongle", 0);
	print_status(coder, "has taken a dongle", 0);
}

t_heap_node	heap_first(t_min_heap *heap)
{
	if (heap->size == 0)
		return ((t_heap_node){-1, 0});
	else
		return (heap->data[0]);
}
