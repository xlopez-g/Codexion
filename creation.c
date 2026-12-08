/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 12:03:20 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/08 21:06:25 by xlopez-g         ###   ########.fr       */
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

long	time_in_micros(t_coder *coder)
{
	long			time_now;
	long			time_init;
	long			final_time;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	time_init = coder->simulation->initial_time;
	time_now = (tv.tv_sec * 1000000 + tv.tv_usec);
	final_time = time_now - time_init;
	return (final_time);
}

long	time_in_ms(t_coder *coder)
{
	long			time;

	time = time_in_micros(coder) / 1000;
	return (time);
}

long	get_last_compile(t_coder *coder)
{
	long	result;

	pthread_mutex_lock(&coder->coder_mutex);
	result = coder->last_compile;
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

int	print_status(t_coder *coder, char *str)
{
	int		result;
	long	time;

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

int	create_min_heap(t_simulation *simulation)
{
	int			i;
	int			number_of_coders;
	t_min_heap	*heap;

	i = 0;
	number_of_coders = simulation->data.number_of_coders;
	while (i < number_of_coders)
	{
		heap = malloc(sizeof(t_min_heap));
		if (heap == NULL)
			return (garbage_collector(simulation));
		memset(heap, 0, sizeof(t_min_heap));
		simulation->dongles[i].wait_queue = heap;
		heap->data = malloc(sizeof(t_heap_node) * number_of_coders);
		if (heap->data == NULL)
			return (garbage_collector(simulation));
		memset(heap->data, 0, sizeof(t_heap_node) * number_of_coders);
		heap->size = 0;
		heap->capacity = number_of_coders;
		i++;
	}
	return (0);
}

int	create_dongles(t_simulation *simulation)
{
	int			i;
	int			number_of_coders;

	number_of_coders = simulation->data.number_of_coders;
	simulation->dongles = malloc(sizeof(t_dongle) * number_of_coders);
	if (!simulation->dongles)
		return (garbage_collector(simulation));
	memset(simulation->dongles, 0, sizeof(t_dongle) * number_of_coders);
	i = 0;
	while (i < number_of_coders)
	{
		pthread_mutex_init(&simulation->dongles[i].dongle_mutex, NULL);
		pthread_cond_init(&simulation->dongles[i].dongle_cond, NULL);
		simulation->dongles[i].dongle_id = i;
		simulation->dongles[i].available = 1;
		simulation->dongles[i].last_release = -simulation->data.dongle_cooldown * 1000;
		i++;
	}
	return (create_min_heap(simulation));
}

int	ft_sleep_in_micros(long micros, t_coder *coder)
{
	long	start;

	if (micros <= 0)
		return (0);
	start = time_in_micros(coder);
	while ((time_in_micros(coder) - start) < micros)
	{
		if (is_simulation_over(coder->simulation) == 0)
			usleep(500);
		else
			return (1);
	}
	return (0);
}

int	ft_sleep(long ms, t_coder *coder)
{
	int	result;
	
	result = ft_sleep_in_micros(ms * 1000, coder);
	return (result);
}

void	release_dongle(t_dongle *dongle, t_coder *coder)
{
	long	time;

	pthread_mutex_lock(&dongle->dongle_mutex);
	time = time_in_micros(coder);
	dongle->available = 1;
	dongle->last_release = time;
	pthread_cond_broadcast(&dongle->dongle_cond);
	pthread_mutex_unlock(&dongle->dongle_mutex);
}

int	release_dongles(t_coder *coder)
{
	release_dongle(coder->left_dongle, coder);
	release_dongle(coder->right_dongle, coder);
	return (0);
}

t_heap_node	node_to_queue(t_coder *coder)
{
	t_heap_node	node;

	node.id = coder->coder_id;
	if (strcmp(coder->simulation->data.scheduler, "fifo") == 0)
	{
		node.priority = time_in_micros(coder);
	}
	else
	{
		node.priority = (get_last_compile(coder)
				+ coder->simulation->data.time_to_burnout * 1000);
	}
	return (node);
}

void	dongle_on_hand(t_dongle *dongle, t_coder *coder)
{
	pop_first(dongle->wait_queue);
	dongle->available = 0;
	pthread_mutex_unlock(&dongle->dongle_mutex);
	print_status(coder, "has taken a dongle");
}

int	take_dongle(t_dongle *dongle, t_coder *coder)
{
	long	left_time;

	pthread_mutex_lock(&dongle->dongle_mutex);
	heap_push(dongle->wait_queue, node_to_queue(coder));
	while (is_simulation_over(coder->simulation) == 0)
	{
		while ((is_simulation_over(coder->simulation) == 0
				&& (dongle->available == 0
					|| (heap_first(dongle->wait_queue).id != coder->coder_id))))
			pthread_cond_wait(&dongle->dongle_cond, &dongle->dongle_mutex);
		if (is_simulation_over(coder->simulation) == 1)
			break ;
		left_time = coder->simulation->data.dongle_cooldown * 1000
			- (time_in_micros(coder) - dongle->last_release);
		if (left_time <= 0
			&& heap_first(dongle->wait_queue).id == coder->coder_id)
			break ;
		pthread_mutex_unlock(&dongle->dongle_mutex);
		ft_sleep_in_micros(left_time, coder);
		pthread_mutex_lock(&dongle->dongle_mutex);
	}
	if (is_simulation_over(coder->simulation) == 1)
		return (pthread_mutex_unlock(&dongle->dongle_mutex), 1);
	dongle_on_hand(dongle, coder);
	return (0);
}

int	take_dongles(t_coder *coder)
{
	if ((coder->coder_id - 1) % 2 == 0)
	{
		if (take_dongle(coder->right_dongle, coder) == 1)
			return (1);
		if (take_dongle(coder->left_dongle, coder) == 1)
		{
			release_dongle(coder->right_dongle, coder);
			return (1);
		}
	}
	else
	{
		if (take_dongle(coder->left_dongle, coder) == 1)
			return (1);
		if (take_dongle(coder->right_dongle, coder) == 1)
		{
			release_dongle(coder->left_dongle, coder);
			return (1);
		}
	}
	return (0);
}

int	compile(t_coder *coder)
{
	long	time;

	if (coder->simulation->end_simulation == 0)
	{
		pthread_mutex_lock(&coder->coder_mutex);
		time = time_in_micros(coder);
		coder->last_compile = time;
		pthread_mutex_unlock(&coder->coder_mutex);
		print_status(coder, "is compiling");
		ft_sleep(coder->simulation->data.time_to_compile, coder);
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

int	get_compile_number(t_coder *coder)
{
	int	result;

	pthread_mutex_lock(&coder->coder_mutex);
	result = coder->compile_number;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (result);
}

void	*coder_routine(void *in_coder)
{
	t_coder			*coder;
	unsigned int	compiles_required;

	coder = (t_coder *)in_coder;
	compiles_required = coder->simulation->data.compiles_required;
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
			pthread_mutex_unlock(&coder->coder_mutex);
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
	simulation->end_simulation = 1;
	now = time_in_ms(&simulation->coders[i]);
	printf("%ld %d burned out\n", now, simulation->coders[i].coder_id);
	pthread_mutex_unlock(&simulation->end_mutex);
	pthread_mutex_unlock(&simulation->print_mutex);
	return (1);
}

int	check_dead_coder(t_simulation *simulation)
{
	int		i;
	int		number_of_coders;
	int		compile_number;
	long	now;
	long	last_compile_time;
	long	burn_out_time;

	i = 0;
	burn_out_time = simulation->data.time_to_burnout;
	number_of_coders = simulation->data.number_of_coders;
	while (i < number_of_coders)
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

int	create_simulation(t_simulation *simulation)
{
	struct timeval	tv;

	simulation->end_simulation = 0;
	pthread_mutex_init(&simulation->end_mutex, NULL);
	pthread_mutex_init(&simulation->print_mutex, NULL);
	if (create_dongles(simulation) != 0)
		return (mutex_destroy(simulation));
	gettimeofday(&tv, NULL);
	simulation->initial_time = (tv.tv_sec * 1000000 + tv.tv_usec);
	if (create_coders(simulation) != 0)
		return (mutex_destroy(simulation));
	if (pthread_create(&simulation->monitor_thread, NULL, monitor_routine, (void *)simulation) != 0)
		monitor_destroy(simulation);
	pthread_join(simulation->monitor_thread, NULL);
	destroy_coders(simulation);
	garbage_collector(simulation);
	mutex_destroy(simulation);
	return (0);
}
