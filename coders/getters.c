/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getters.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:28:10 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 15:29:47 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_last_compile(t_coder *coder)
{
	long	result;

	pthread_mutex_lock(&coder->coder_mutex);
	result = coder->last_compile;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (result);
}

int	get_compile_number(t_coder *coder)
{
	int	result;

	pthread_mutex_lock(&coder->coder_mutex);
	result = coder->compile_number;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (result);
}

int	is_simulation_over(t_simulation *simulation)
{
	int	result;

	pthread_mutex_lock(&simulation->end_mutex);
	result = simulation->end_simulation;
	pthread_mutex_unlock(&simulation->end_mutex);
	return (result);
}

void	set_simulation_over(t_simulation *simulation)
{
	pthread_mutex_lock(&simulation->end_mutex);
	simulation->end_simulation = 1;
	pthread_mutex_unlock(&simulation->end_mutex);
}
