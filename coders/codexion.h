/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 12:41:50 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 15:35:54 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <string.h>
# include <sys/time.h>

typedef struct s_heap_node
{
	int		id;
	long	priority;
}	t_heap_node;

typedef struct s_min_heap
{
	t_heap_node	*data;
	size_t		size;
	size_t		capacity;
}	t_min_heap;

typedef struct s_data
{
	int				number_of_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	unsigned int	compiles_required;
	long			dongle_cooldown;
	char			*scheduler;

}	t_data;

typedef struct s_simulation	t_simulation;

typedef struct s_dongle
{
	int				dongle_id;
	pthread_mutex_t	dongle_mutex;
	pthread_cond_t	dongle_cond;
	int				available;
	long			last_release;
	t_min_heap		*wait_queue;
}	t_dongle;

typedef struct s_coder
{
	int				coder_id;
	pthread_t		thread;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	pthread_mutex_t	coder_mutex;
	int				compile_number;
	long			last_compile;
	t_simulation	*simulation;
}	t_coder;

typedef struct s_simulation
{
	pthread_t		monitor_thread;
	int				end_simulation;
	pthread_mutex_t	end_mutex;
	pthread_mutex_t	print_mutex;
	long			initial_time;
	int				coder_finished;
	t_data			data;
	t_coder			*coders;
	t_dongle		*dongles;
}	t_simulation;

int			create_simulation(t_simulation *simulation);

int			general_parser(int argc, char **argv);
int			limits_parser(char **argv, t_data *data);
t_data		organizer(char **argv);

long		ft_atol(const char *nptr);
int			checknbr_str(char *str);

void		shift_up(t_min_heap *heap, size_t position);
void		shift_down(t_min_heap *heap, size_t position);
t_heap_node	pop_first(t_min_heap *heap);
void		heap_push(t_min_heap *heap, t_heap_node node);
t_heap_node	heap_first(t_min_heap *heap);

long		get_last_compile(t_coder *coder);
int			get_compile_number(t_coder *coder);
int			is_simulation_over(t_simulation *simulation);
void		set_simulation_over(t_simulation *simulation);

long		time_in_micros(t_coder *coder);
long		time_in_ms(t_coder *coder);
int			ft_sleep_in_micros(long micros, t_coder *coder);
int			ft_sleep(long ms, t_coder *coder);
int			wait_cooldown(t_dongle *dongle, t_coder *coder);

void		queue_both_dongles(t_dongle *first,
				t_dongle *second, t_coder *coder);
void		remove_both_from_queue(t_dongle *first,	t_dongle *second,
				t_coder *coder);
void		release_dongle(t_dongle *dongle, t_coder *coder);
int			release_dongles(t_coder *coder);
int			take_dongles(t_coder *coder);

void		*coder_routine(void *in_coder);

void		select_dongles(t_coder *coder, t_dongle **first, t_dongle **second);
long		cooldown_left(t_dongle *dongle, t_coder *coder);
int			wait_until_head(t_dongle *dongle, t_coder *coder);
void		pair_on_hand(t_dongle *first, t_dongle *second, t_coder *coder);
t_heap_node	heap_first(t_min_heap *heap);

void		*monitor_routine(void *in_data);
int			check_coder_compiles(t_simulation *simulation);

int			create_coders(t_simulation *simulation);

int			remove_initialize(t_simulation *simulation, int coder_id);
void		destroy_coders(t_simulation *simulation);
int			mutex_destroy(t_simulation *simulation);
int			monitor_destroy(t_simulation *simulation);

int			create_dongles(t_simulation *simulation);
t_heap_node	node_to_queue(t_coder *coder);
void		wake_up_dongles(t_simulation *simulation);

int			print_status(t_coder *coder, char *str, int is_compile);
int			garbage_collector(t_simulation *simulation);

void		remove_from_queue(t_dongle *dongle, t_coder *coder);

#endif
