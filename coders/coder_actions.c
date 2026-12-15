/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:40:36 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/15 12:24:24 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	compile(t_coder *coder)
{
	long	time;

	if (is_simulation_over(coder->simulation) == 1)
		return (1);
	pthread_mutex_lock(&coder->coder_mutex);
	time = time_in_micros(coder);
	coder->last_compile = time;
	pthread_mutex_unlock(&coder->coder_mutex);
	print_status(coder, "is compiling");
	ft_sleep(coder->simulation->data.time_to_compile, coder);
	if (is_simulation_over(coder->simulation) == 0)
	{
		pthread_mutex_lock(&coder->coder_mutex);
		coder->compile_number++;
		pthread_mutex_unlock(&coder->coder_mutex);
	}
	return (0);
}

int	debug(t_coder *coder)
{
	print_status(coder, "is debugging");
	ft_sleep(coder->simulation->data.time_to_debug, coder);
	return (0);
}

int	refactor(t_coder *coder)
{
	print_status(coder, "is refactoring");
	ft_sleep(coder->simulation->data.time_to_refactor, coder);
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
