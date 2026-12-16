/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:40:36 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 14:43:32 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	compile(t_coder *coder)
{
	if (print_status(coder, "is compiling", 1) == 1)
		return (1);
	ft_sleep(coder->simulation->data.time_to_compile, coder);
	if (is_simulation_over(coder->simulation) == 0)
	{
		pthread_mutex_lock(&coder->coder_mutex);
		coder->compile_number++;
		pthread_mutex_unlock(&coder->coder_mutex);
		if ((unsigned int)coder->compile_number
			== coder->simulation->data.compiles_required)
		{
			pthread_mutex_lock(&coder->simulation->end_mutex);
			coder->simulation->coder_finished++;
			if (coder->simulation->coder_finished
				>= coder->simulation->data.number_of_coders)
				coder->simulation->end_simulation = 1;
			pthread_mutex_unlock(&coder->simulation->end_mutex);
			wake_up_dongles(coder->simulation);
		}
	}
	return (0);
}

int	debug(t_coder *coder)
{
	if (is_simulation_over(coder->simulation) == 1)
		return (1);
	else
	{
		print_status(coder, "is debugging", 0);
		ft_sleep(coder->simulation->data.time_to_debug, coder);
	}
	return (0);
}

int	refactor(t_coder *coder)
{
	if (is_simulation_over(coder->simulation) == 1)
		return (1);
	else
	{
		print_status(coder, "is refactoring", 0);
		ft_sleep(coder->simulation->data.time_to_refactor, coder);
	}
	return (0);
}

void	*coder_routine(void *in_coder)
{
	t_coder			*coder;
	unsigned int	compiles_required;

	coder = (t_coder *)in_coder;
	compiles_required = coder->simulation->data.compiles_required;
	if (coder->coder_id % 2 == 0
		&& coder->simulation->data.number_of_coders > 1)
		ft_sleep_in_micros(500, coder);
	while ((unsigned int)get_compile_number(coder) < compiles_required
		&& is_simulation_over(coder->simulation) == 0)
	{
		if (take_dongles(coder) == 1)
			break ;
		if (is_simulation_over(coder->simulation) == 0)
			compile(coder);
		release_dongles(coder);
		if (is_simulation_over(coder->simulation) == 0)
			debug(coder);
		if (is_simulation_over(coder->simulation) == 0)
			refactor(coder);
	}
	return (NULL);
}
