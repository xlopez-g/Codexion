/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_management2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:26:47 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 15:28:25 by xlopez-g         ###   ########.fr       */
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

void	queue_both_dongles(t_dongle *first, t_dongle *second, t_coder *coder)
{
	t_heap_node	node;

	node = node_to_queue(coder);
	pthread_mutex_lock(&first->dongle_mutex);
	heap_push(first->wait_queue, node);
	pthread_mutex_unlock(&first->dongle_mutex);
	pthread_mutex_lock(&second->dongle_mutex);
	heap_push(second->wait_queue, node);
	pthread_mutex_unlock(&second->dongle_mutex);
}

void	remove_both_from_queue(t_dongle *first,
	t_dongle *second, t_coder *coder)
{
	pthread_mutex_lock(&first->dongle_mutex);
	remove_from_queue(first, coder);
	pthread_mutex_unlock(&first->dongle_mutex);
	pthread_mutex_lock(&second->dongle_mutex);
	remove_from_queue(second, coder);
	pthread_mutex_unlock(&second->dongle_mutex);
}
