/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destruction.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:51:41 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/11 16:52:27 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	remove_initialize(t_simulation *simulation, int coder_id)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&simulation->end_mutex);
	simulation->end_simulation = 1;
	pthread_mutex_unlock(&simulation->end_mutex);
	wake_up_dongles(simulation);
	while (i < coder_id)
	{
		pthread_join(simulation->coders[i].thread, NULL);
		pthread_mutex_destroy(&simulation->coders[i].coder_mutex);
		i++;
	}
	return (garbage_collector(simulation));
}

void	destroy_coders(t_simulation *simulation)
{
	int	i;

	i = 0;
	while (i < simulation->data.number_of_coders)
	{
		pthread_join(simulation->coders[i].thread, NULL);
		pthread_mutex_destroy(&simulation->coders[i].coder_mutex);
		i++;
	}
}

int	mutex_destroy(t_simulation *simulation)
{
	pthread_mutex_destroy(&simulation->print_mutex);
	pthread_mutex_destroy(&simulation->end_mutex);
	return (1);
}

int	monitor_destroy(t_simulation *simulation)
{
	pthread_mutex_lock(&simulation->end_mutex);
	simulation->end_simulation = 1;
	pthread_mutex_unlock(&simulation->end_mutex);
	wake_up_dongles(simulation);
	destroy_coders(simulation);
	garbage_collector(simulation);
	return (mutex_destroy(simulation));
}
