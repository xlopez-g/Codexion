/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:46:23 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/12 17:47:59 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	check_coder_compiles(t_simulation *simulation)
{
	int	i;
	int	number_of_coders;
	int	compile_number;

	number_of_coders = simulation->data.number_of_coders;
	i = 0;
	while (i < number_of_coders)
	{
		pthread_mutex_lock(&simulation->coders[i].coder_mutex);
		compile_number = simulation->coders[i].compile_number;
		pthread_mutex_unlock(&simulation->coders[i].coder_mutex);
		if ((unsigned int)compile_number < simulation->data.compiles_required)
			return (0);
		i++;
	}
	return (1);
}

int	game_over(t_simulation *simulation, int i)
{
	long	now;

	pthread_mutex_lock(&simulation->print_mutex);
	pthread_mutex_lock(&simulation->end_mutex);
	now = time_in_micros(&simulation->coders[i]);
	if (now - get_last_compile(&simulation->coders[i])
		< simulation->data.time_to_burnout * 1000)
	{
		pthread_mutex_unlock(&simulation->end_mutex);
		pthread_mutex_unlock(&simulation->print_mutex);
		return (0);
	}
	simulation->end_simulation = 1;
	printf("%ld %d burned out\n", now / 1000, simulation->coders[i].coder_id);
	pthread_mutex_unlock(&simulation->end_mutex);
	pthread_mutex_unlock(&simulation->print_mutex);
	return (1);
}

int	check_dead_coder(t_simulation *simulation)
{
	int		i;
	int		compile_number;
	long	now;
	long	last_compile_time;
	long	burn_out_time;

	i = 0;
	burn_out_time = simulation->data.time_to_burnout;
	while (i < simulation->data.number_of_coders)
	{
		compile_number = get_compile_number(&simulation->coders[i]);
		last_compile_time = get_last_compile(&simulation->coders[i]);
		if ((unsigned int)compile_number < simulation->data.compiles_required)
		{
			now = time_in_micros(&simulation->coders[i]);
			if ((now - last_compile_time) >= burn_out_time * 1000)
				return (game_over(simulation, i));
		}
		i++;
	}
	return (0);
}

void	*monitor_routine(void *in_data)
{
	t_simulation	*simulation;

	simulation = (t_simulation *)in_data;
	while (is_simulation_over(simulation) == 0)
	{
		if (check_dead_coder(simulation) == 1)
		{
			wake_up_dongles(simulation);
		}
		else if (check_coder_compiles(simulation) == 1)
		{
			pthread_mutex_lock(&simulation->end_mutex);
			simulation->end_simulation = 1;
			pthread_mutex_unlock(&simulation->end_mutex);
			wake_up_dongles(simulation);
		}
		usleep(500);
	}
	return (NULL);
}
