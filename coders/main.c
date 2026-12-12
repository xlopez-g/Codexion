/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:54:26 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/12 11:46:51 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_data			data;
	t_simulation	*simulation;

	if (general_parser(argc, argv) == 0)
		return (1);
	data = organizer(argv);
	if (limits_parser(argv, &data) == 1)
		return (1);
	simulation = malloc(sizeof(t_simulation));
	if (simulation == NULL)
		return (1);
	memset(simulation, 0, sizeof(t_simulation));
	simulation->data = data;
	if (create_simulation(simulation) != 0)
	{
		free(simulation);
		return (1);
	}
	free(simulation);
	return (0);
}
