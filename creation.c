/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 12:03:20 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/02 11:48:23 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	time_in_ms(t_coder *coder)
{
	long			time_now;
	long			time_init;
	long			final_time;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	time_init = coder->simulation->initial_time;
	time_now = (tv.tv_sec * 1000 + tv.tv_usec / 1000);
	final_time = time_now - time_init;
	return (final_time);
}

int	is_simulation_over(t_simulation *simulation)
{
	int	result;

	pthread_mutex_lock(&simulation->end_mutex);
	result = simulation->end_simulation;
	pthread_mutex_unlock(&simulation->end_mutex);
	return (result);
}

int	print_status(t_coder *coder, long time, char *str)
{
	int	result;

	result = 1;
	pthread_mutex_lock(&coder->simulation->print_mutex);
	if (is_simulation_over(coder->simulation) == 0)
	{
		time = time_in_ms(coder);
		printf("%ld %d %s\n", time, coder->coder_id, str);
		result = 0;
	}
	pthread_mutex_unlock(&coder->simulation->print_mutex);
	return (result);
}

int	create_dongles(t_simulation *simulation)
{
	int			i;
	int			number_of_coders;

	number_of_coders = simulation->data.number_of_coders;
	simulation->dongles = malloc(sizeof(t_dongle) * number_of_coders);
	if (!simulation->dongles)
		return (1);
	i = 0;
	while (i < number_of_coders)
	{
		pthread_mutex_init(&simulation->dongles[i].dongle_mutex, NULL);
		pthread_cond_init(&simulation->dongles[i].dongle_cond, NULL);
		simulation->dongles[i].dongle_id = i;
		simulation->dongles[i].available = 1;
		simulation->dongles[i].last_release = 0;
		i++;
	}
	return (0);
}

int	ft_sleep(long ms, t_coder *coder)
{
	long	start;

	start = time_in_ms(coder);
	while ((time_in_ms(coder) - start) < ms)
	{
		if (is_simulation_over(coder->simulation) == 0)
			usleep(1000);
		else
			return (1);
	}
	return (0);
}

int	release_dongle(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->dongle_mutex);
	dongle->available = 1;
	pthread_mutex_unlock(&dongle->dongle_mutex);
	return (0);
}

int	release_dongles(t_coder *coder)
{
	long	time;

	pthread_mutex_lock(&coder->left_dongle->dongle_mutex);
	coder->left_dongle->available = 1;
	pthread_cond_broadcast(&coder->left_dongle->dongle_cond);
	pthread_mutex_lock(&coder->right_dongle->dongle_mutex);
	coder->right_dongle->available = 1;
	time = time_in_ms(coder);
	coder->left_dongle->last_release = time;
	coder->right_dongle->last_release = time;
	pthread_cond_broadcast(&coder->right_dongle->dongle_cond);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
	pthread_mutex_unlock(&coder->right_dongle->dongle_mutex);
}

int	take_left_dongle(t_coder *coder)
{
	long	time;
	long	cooldown;

	pthread_mutex_lock(&coder->left_dongle->dongle_mutex);
	while (coder->left_dongle->available == 0 && is_simulation_over(coder->simulation) == 0)
	{
		pthread_cond_wait(&coder->left_dongle->dongle_cond, &coder->left_dongle->dongle_mutex);
	}
	if (is_simulation_over(coder->simulation) == 1)
	{
		pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
		return (1);
	}
	cooldown = coder->simulation->data.dongle_cooldown;
	if ((time_in_ms(coder) - coder->left_dongle->last_release) < cooldown)
		ft_sleep(cooldown, coder);
	coder->left_dongle->available = 0;
	time = time_in_ms(coder);
	print_status(coder, time, "has taken a dongle");
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
	return (0);
}

int	take_right_dongle(t_coder *coder)
{
	long	time;
	long	cooldown;

	pthread_mutex_lock(&coder->right_dongle->dongle_mutex);
	while (coder->right_dongle->available == 0 && is_simulation_over(coder->simulation) == 0)
	{
		pthread_cond_wait(&coder->right_dongle->dongle_cond, &coder->right_dongle->dongle_mutex);
	}
	if (is_simulation_over(coder->simulation) == 1)
	{
		pthread_mutex_unlock(&coder->right_dongle->dongle_mutex);
		return (1);
	}
	cooldown = coder->simulation->data.dongle_cooldown;
	if ((time_in_ms(coder) - coder->right_dongle->last_release) < cooldown)
		ft_sleep(cooldown, coder);
	coder->right_dongle->available = 0;
	time = time_in_ms(coder);
	print_status(coder, time, "has taken a dongle");
	pthread_mutex_unlock(&coder->right_dongle->dongle_mutex);
	return (0);
}

int	take_dongles(t_coder *coder)
{
	if ((coder->coder_id - 1) % 2 == 0)
	{
		if (take_right_dongle(coder) == 1)
			return (1);
		if (take_left_dongle(coder) == 1)
		{
			release_dongle(coder->right_dongle);
			return (1);
		}
	}
	else
	{
		if (take_left_dongle(coder) == 1)
			return (1);
		if (take_right_dongle(coder) == 1)
		{
			release_dongle(coder->left_dongle);
			return (1);
		}
	}
	return (0);
}

int	compile(t_coder *coder)
{
	long	time;

	time = time_in_ms(coder);
	print_status(coder, time, "is compiling");
	pthread_mutex_lock(&coder->coder_mutex);
	coder->last_compile = time;
	pthread_mutex_unlock(&coder->coder_mutex);
	ft_sleep(coder->simulation->data.time_to_compile, coder);
	pthread_mutex_lock(&coder->coder_mutex);
	coder->compile_number++;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (0);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
}

int	debug(t_coder *coder)
{
	long	time;

	time = time_in_ms(coder);
	print_status(coder, time, "is debugging");
	ft_sleep(coder->simulation->data.time_to_debug, coder);
	return (0);
}

int	refactor(t_coder *coder)
{
	long	time;

	time = time_in_ms(coder);
	print_status(coder, time, "is refactoring");
	ft_sleep(coder->simulation->data.time_to_refactor, coder);
	return (0);
}

void	*coder_routine(void *in_coder)
{
	t_coder	*coder;
	int		compiles_required;

	coder = (t_coder *)in_coder;
	compiles_required = coder->simulation->data.compiles_required;
	while (coder->compile_number != compiles_required && is_simulation_over(coder->simulation) == 0)
	{
		if (is_simulation_over(coder->simulation) == 0)
			if (take_dongles(coder) == 1)
				break;
		if (is_simulation_over(coder->simulation) == 0)
			compile(coder);
		release_dongles(coder);
		if (is_simulation_over(coder->simulation) == 0)
			debug(coder);
		if (is_simulation_over(coder->simulation) == 0)
			refactor(coder);
	}
}

int	initialize_coder(t_coder *coder)
{
	int		i;
	void	*routine;
	void	*void_coder;

	if (pthread_mutex_init(&coder->coder_mutex, NULL) != 0)
		return (1);
	routine = (void *)coder_routine;
	void_coder = (void *)coder;
	if (pthread_create(&coder->thread, NULL, routine, void_coder) != 0)
		return (1);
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

int	create_coders(t_simulation *simulation)
{
	int		i;
	int		right;
	int		number_of_coders;

	i = 0;
	number_of_coders = simulation->data.number_of_coders;
	simulation->coders = malloc(sizeof(t_coder) * number_of_coders);
	if (simulation->coders == NULL)
		return (1);
	while (i < simulation->data.number_of_coders)
	{
		right = right_dongle(i, simulation->data.number_of_coders);
		simulation->coders[i].coder_id = i + 1;
		simulation->coders[i].compile_number = 0;
		simulation->coders[i].last_compile = 0;
		simulation->coders[i].left_dongle = &simulation->dongles[i];
		simulation->coders[i].right_dongle = &simulation->dongles[right];
		simulation->coders[i].simulation = simulation;
		if (initialize_coder(&simulation->coders[i]) != 0)
			return (2);
		i++;
	}
	return (0);
}

int	destroy_coders(t_simulation *simulation)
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
		if (compile_number < simulation->data.compiles_required)
			return (0);
		i++;
	}
	return (1);
}

int	check_dead_coder(t_simulation *simulation)
{
	int		i;
	int		number_of_coders;
	long	time_now;
	long	last_compile_time;
	long	burn_out_time;

	i = 0;
	burn_out_time = simulation->data.time_to_burnout;
	number_of_coders = simulation->data.number_of_coders;
	while (i < number_of_coders)
	{
		time_now = time_in_ms(&simulation->coders[i]);
		pthread_mutex_lock(&simulation->coders[i].coder_mutex);
		last_compile_time = simulation->coders[i].last_compile;
		pthread_mutex_unlock(&simulation->coders[i].coder_mutex);
		if ((time_now - last_compile_time) >= burn_out_time)
		{
			pthread_mutex_lock(&simulation->end_mutex);
			pthread_mutex_lock(&simulation->print_mutex);
			simulation->end_simulation = 1;
			printf("--%d-- Burned out\n", simulation->coders[i].coder_id);
			pthread_mutex_unlock(&simulation->end_mutex);
			pthread_mutex_unlock(&simulation->print_mutex);
			return (1);
		}
		i++;
	}
	return (0);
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

void	*monitor_routine(void *in_data)
{
	t_simulation	*simulation;

	simulation = (t_simulation *)in_data;
	while (is_simulation_over(simulation) == 0)
	{
		if (check_dead_coder(simulation) == 1)
		{
			pthread_mutex_lock(&simulation->end_mutex);
			simulation->end_simulation = 1;
			printf("Burned out\n");
			wake_up_dongles(simulation);
			pthread_mutex_unlock(&simulation->end_mutex);
		}
		else if (check_coder_compiles(simulation) == 1)
		{
			pthread_mutex_lock(&simulation->end_mutex);
			simulation->end_simulation = 1;
			printf("All compilations OK\n");
			pthread_mutex_unlock(&simulation->end_mutex);
		}
		usleep(1000);
	}
	printf("end!");
	return (NULL);
}

int	create_simulation(t_simulation *simulation)
{
	pthread_t		monitor_thread;
	int				res;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	simulation->end_simulation = 0;
	simulation->initial_time = (tv.tv_sec * 1000 + tv.tv_usec / 1000);
	pthread_mutex_init(&simulation->end_mutex, NULL);
	pthread_mutex_init(&simulation->print_mutex, NULL);
	pthread_cond_init(&simulation->monitor_cond, NULL);
	create_dongles(simulation);
	res = create_coders(simulation);
	pthread_create(&monitor_thread, NULL, monitor_routine, (void *)simulation);
	destroy_coders(simulation);
	pthread_join(monitor_thread, NULL);
	pthread_cond_destroy(&simulation->monitor_cond);
	pthread_mutex_destroy(&simulation->end_mutex);
	pthread_mutex_destroy(&simulation->print_mutex);
	printf("d\n");
	return (0);
}
