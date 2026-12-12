/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:47:39 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/11 18:09:17 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	initialize_coder(t_coder *coder)
{
	void	*routine;
	void	*void_coder;

	if (pthread_mutex_init(&coder->coder_mutex, NULL) != 0)
		return (1);
	routine = (void *)coder_routine;
	void_coder = (void *)coder;
	if (pthread_create(&coder->thread, NULL, routine, void_coder) != 0)
	{
		pthread_mutex_destroy(&coder->coder_mutex);
		return (1);
	}
	return (0);
}

int	right_dongle(int i, int numbers_of_coders)
{
	int	right;

	if (i != numbers_of_coders - 1)
		right = i + 1;
	else
		right = 0;
	return (right);
}

void	define_coders(t_simulation *simulation, int i)
{
	int	right;

	right = right_dongle(i, simulation->data.number_of_coders);
	simulation->coders[i].coder_id = i + 1;
	simulation->coders[i].compile_number = 0;
	simulation->coders[i].last_compile = 0;
	simulation->coders[i].left_dongle = &simulation->dongles[i];
	simulation->coders[i].right_dongle = &simulation->dongles[right];
	simulation->coders[i].simulation = simulation;
}

int	create_coders(t_simulation *simulation)
{
	int		i;
	int		number_of_coders;

	i = 0;
	number_of_coders = simulation->data.number_of_coders;
	simulation->coders = malloc(sizeof(t_coder) * number_of_coders);
	if (simulation->coders == NULL)
		return (garbage_collector(simulation));
	memset(simulation->coders, 0, sizeof(t_coder) * number_of_coders);
	while (i < simulation->data.number_of_coders)
	{
		define_coders(simulation, i);
		i++;
	}
	i = 0;
	while (i < simulation->data.number_of_coders)
	{
		if (initialize_coder(&simulation->coders[i]) != 0)
			return (remove_initialize(simulation, i));
		i++;
	}
	return (0);
}
