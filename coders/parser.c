/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 19:32:17 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/12 11:47:51 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	general_parser(int argc, char **argv)
{
	int	i;

	if (argc != 9)
	{
		printf("Error: Expected 8 arguments\n");
		return (0);
	}
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
	{
		printf("Error: Scheduler needs to be 'edf' or 'fifo'\n");
		return (0);
	}
	i = 1;
	while (i < 8)
	{
		if (checknbr_str(argv[i]) == 0)
		{
			printf("Error: Argument %d needs to be a valid integer\n", i);
			return (0);
		}
		i++;
	}
	return (1);
}

int	limits_parser(char **argv, t_data *data)
{
	long	n_coders;
	long	compiles;

	n_coders = ft_atol(argv[1]);
	compiles = ft_atol(argv[6]);
	if (n_coders < 1 || n_coders > __INT_MAX__)
		printf("Error: Invalid number of coders\n");
	else if (compiles < 1 || compiles > __INT_MAX__)
		printf("Error: Number of compiles must be a valid integer\n");
	else if (data->time_to_burnout <= 0 || data->time_to_compile < 0
		|| data->time_to_debug < 0 || data->time_to_refactor < 0
		|| data->dongle_cooldown < 0 || data->time_to_burnout > __INT_MAX__
		|| data->time_to_compile > __INT_MAX__
		|| data->time_to_debug > __INT_MAX__
		|| data->time_to_refactor > __INT_MAX__
		|| data->dongle_cooldown > __INT_MAX__)
		printf("Error: Time values must be valid non-negative integers\n");
	else
		return (0);
	return (1);
}

t_data	organizer(char **argv)
{
	t_data	data;

	data.number_of_coders = atoi(argv[1]);
	data.time_to_burnout = ft_atol(argv[2]);
	data.time_to_compile = ft_atol(argv[3]);
	data.time_to_debug = ft_atol(argv[4]);
	data.time_to_refactor = ft_atol(argv[5]);
	data.compiles_required = (unsigned int)atoi(argv[6]);
	data.dongle_cooldown = ft_atol(argv[7]);
	data.scheduler = argv[8];
	return (data);
}

void	printf_organizer(t_data data)
{
	printf("%d", data.number_of_coders);
	printf("\n%ld", data.time_to_burnout);
	printf("\n%ld", data.time_to_compile);
	printf("\n%ld", data.time_to_debug);
	printf("\n%ld", data.time_to_refactor);
	printf("\n%d", data.compiles_required);
	printf("\n%ld", data.dongle_cooldown);
	printf("\n%s\n", data.scheduler);
}
