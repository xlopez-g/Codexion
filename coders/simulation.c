/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 12:03:20 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/15 21:32:26 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	garbage_collector(t_simulation *simulation)
{
	int	number_of_coders;
	int	i;

	if (!simulation)
		return (1);
	i = 0;
	number_of_coders = simulation->data.number_of_coders;
	while (i < number_of_coders)
	{
		if (simulation->dongles)
		{
			pthread_mutex_destroy(&simulation->dongles[i].dongle_mutex);
			pthread_cond_destroy(&simulation->dongles[i].dongle_cond);
			if (simulation->dongles[i].wait_queue)
			{
				free(simulation->dongles[i].wait_queue->data);
				free(simulation->dongles[i].wait_queue);
			}
		}
		i++;
	}
	free(simulation->dongles);
	free(simulation->coders);
	return (1);
}

int	print_status(t_coder *coder, char *str, int is_compile)
{
	int		result;
	long	time;

	result = 1;
	pthread_mutex_lock(&coder->simulation->print_mutex);
	if (is_simulation_over(coder->simulation) == 0)
	{
		time = time_in_micros(coder);
		if (is_compile == 1)
		{
			pthread_mutex_lock(&coder->coder_mutex);
			coder->last_compile = time;
			pthread_mutex_unlock(&coder->coder_mutex);
		}
		printf("%ld %d %s\n", time / 1000, coder->coder_id, str);
		result = 0;
	}
	pthread_mutex_unlock(&coder->simulation->print_mutex);
	return (result);
}

int	create_simulation(t_simulation *simulation)
{
	struct timeval	tv;

	simulation->end_simulation = 0;
	pthread_mutex_init(&simulation->end_mutex, NULL);
	pthread_mutex_init(&simulation->print_mutex, NULL);
	simulation->coder_finished = 0;
	if (create_dongles(simulation) != 0)
		return (mutex_destroy(simulation));
	gettimeofday(&tv, NULL);
	simulation->initial_time = (tv.tv_sec * 1000000 + tv.tv_usec);
	if (create_coders(simulation) != 0)
		return (mutex_destroy(simulation));
	if (pthread_create(&simulation->monitor_thread, NULL,
			monitor_routine, (void *)simulation) != 0)
		return (monitor_destroy(simulation));
	pthread_join(simulation->monitor_thread, NULL);
	destroy_coders(simulation);
	garbage_collector(simulation);
	mutex_destroy(simulation);
	return (0);
}
