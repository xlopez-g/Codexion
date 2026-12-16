/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_creation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:43:19 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 12:45:59 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	create_min_heap(t_simulation *simulation)
{
	int			i;
	int			number_of_coders;
	t_min_heap	*heap;

	i = 0;
	number_of_coders = simulation->data.number_of_coders;
	while (i < number_of_coders)
	{
		heap = malloc(sizeof(t_min_heap));
		if (heap == NULL)
			return (garbage_collector(simulation));
		memset(heap, 0, sizeof(t_min_heap));
		simulation->dongles[i].wait_queue = heap;
		heap->data = malloc(sizeof(t_heap_node) * number_of_coders);
		if (heap->data == NULL)
			return (garbage_collector(simulation));
		memset(heap->data, 0, sizeof(t_heap_node) * number_of_coders);
		heap->size = 0;
		heap->capacity = number_of_coders;
		i++;
	}
	return (0);
}

int	create_dongles(t_simulation *simulation)
{
	int		i;
	int		number_of_coders;
	long	cooldown;

	number_of_coders = simulation->data.number_of_coders;
	simulation->dongles = malloc(sizeof(t_dongle) * number_of_coders);
	if (!simulation->dongles)
		return (garbage_collector(simulation));
	memset(simulation->dongles, 0, sizeof(t_dongle) * number_of_coders);
	i = 0;
	while (i < number_of_coders)
	{
		pthread_mutex_init(&simulation->dongles[i].dongle_mutex, NULL);
		pthread_cond_init(&simulation->dongles[i].dongle_cond, NULL);
		simulation->dongles[i].dongle_id = i;
		simulation->dongles[i].available = 1;
		cooldown = simulation->data.dongle_cooldown * 1000;
		simulation->dongles[i].last_release = -cooldown;
		i++;
	}
	return (create_min_heap(simulation));
}

t_heap_node	node_to_queue(t_coder *coder)
{
	t_heap_node	node;

	node.id = coder->coder_id;
	if (strcmp(coder->simulation->data.scheduler, "fifo") == 0)
	{
		node.priority = time_in_micros(coder);
	}
	else
	{
		node.priority = (get_last_compile(coder)
				+ coder->simulation->data.time_to_burnout * 1000);
	}
	return (node);
}

void	wake_up_dongles(t_simulation *simulation)
{
	int	i;
	int	number_of_coders;

	i = 0;
	number_of_coders = simulation->data.number_of_coders;
	while (i < number_of_coders)
	{
		pthread_mutex_lock(&simulation->dongles[i].dongle_mutex);
		pthread_cond_broadcast(&simulation->dongles[i].dongle_cond);
		pthread_mutex_unlock(&simulation->dongles[i].dongle_mutex);
		i++;
	}
}

void	remove_from_queue(t_dongle *dongle, t_coder *coder)
{
	t_min_heap	*heap;
	size_t		i;
	size_t		last;

	heap = dongle->wait_queue;
	i = 0;
	while (i < heap->size)
	{
		if (heap->data[i].id == coder->coder_id)
		{
			last = heap->size - 1;
			heap->size--;
			if (i != last)
			{
				heap->data[i] = heap->data[last];
				if (i > 0 && heap->data[i].priority
					< heap->data[(i - 1) / 2].priority)
					shift_up(heap, i);
				else
					shift_down(heap, i);
			}
			return ;
		}
		i++;
	}
}
