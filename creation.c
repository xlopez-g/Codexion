/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 12:03:20 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/11/30 15:50:04 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"


long	time_in_ms(t_coder *coder)
{
	long	time_now;
	long	time_init;
	long	final_time;
	struct timeval tv;

	gettimeofday(&tv, NULL);
	time_init = coder->simulation->initial_time;
	time_now = (tv.tv_sec * 1000 + tv.tv_usec / 1000);
	final_time = time_now - time_init;
	return(final_time);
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

int	take_left_dongle(t_coder *coder)
{
	long	time;

	pthread_mutex_lock(&coder->left_dongle->dongle_mutex);
	while (coder->left_dongle->available == 0)
	{
		pthread_cond_wait(&coder->left_dongle->dongle_cond, &coder->left_dongle->dongle_mutex);
	}
	coder->left_dongle->available = 0;
	time = time_in_ms(coder);
	printf("%ld %d has taken a dongle id %d\n", time, coder->coder_id, coder->left_dongle->dongle_id);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
	return (0);
}

int	take_right_dongle(t_coder *coder)
{
	long	time;

	pthread_mutex_lock(&coder->right_dongle->dongle_mutex);
	while (coder->right_dongle->available == 0)
	{
		pthread_cond_wait(&coder->right_dongle->dongle_cond, &coder->right_dongle->dongle_mutex);
	}
	coder->right_dongle->available = 0;
	time = time_in_ms(coder);
	printf("%ld %d has taken a dongle id %d\n", time, coder->coder_id, coder->right_dongle->dongle_id);
	pthread_mutex_unlock(&coder->right_dongle->dongle_mutex);
	return (0);
}

int	take_dongles(t_coder *coder)
{
	if ((coder->coder_id - 1) % 2 == 0)
	{
		take_right_dongle(coder);
		take_left_dongle(coder);
	}
	else
	{
		take_left_dongle(coder);
		take_right_dongle(coder);
	}

	return (0);
}

int	compile(t_coder *coder)
{
	long	time;
	long	start;

	start = coder->simulation->initial_time;
	time = time_in_ms(coder);
	printf("%ld %d is compiling\n", time, coder->coder_id);
	coder->last_compile = time;
	while ((time_in_ms(coder) - start) < coder->simulation->data.time_to_compile)
	{
		if (coder->simulation->end_simulation == 0)
			usleep(1000);
		else
			return (1);
	}
	coder->compile_number++;
	return (0);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);

}

int	debug(t_coder *coder)
{
	long	time;

	time = time_in_ms(coder);
	
	printf("%ld %d is debugging\n", time, coder->coder_id);
	usleep(coder->simulation->data.time_to_debug * 1000);
	return(0);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);

}

int	refactor(t_coder *coder)
{
	long	time;

	time = time_in_ms(coder);
	
	printf("%ld %d is refactorizing\n", time, coder->coder_id);
	usleep(coder->simulation->data.time_to_refactor * 1000);
	return(0);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);

}
int	release_dongles(t_coder *coder)
{
	pthread_mutex_lock(&coder->left_dongle->dongle_mutex);
	coder->left_dongle->available = 1;
	pthread_cond_broadcast(&coder->left_dongle->dongle_cond);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
	pthread_mutex_lock(&coder->right_dongle->dongle_mutex);
	coder->right_dongle->available = 1;
	pthread_cond_broadcast(&coder->right_dongle->dongle_cond);
	pthread_mutex_unlock(&coder->right_dongle->dongle_mutex);
}

void	*coder_routine(void *in_coder)
{
	t_coder	*coder;
	int		compiles_required;

	coder = (t_coder *)in_coder;
	compiles_required = coder->simulation->data.compiles_required;
	while (coder->compile_number != compiles_required)
	{
		if (coder->simulation->end_simulation == 0)
			take_dongles(coder);
		if (coder->simulation->end_simulation == 0)
			compile(coder);
		//coder->compile_number++;
		//debug(coder);
		//refactor(coder);
		if (coder->simulation->end_simulation == 0)
			release_dongles(coder);
		if (coder->simulation->end_simulation == 0)
			debug(coder);
		if (coder->simulation->end_simulation == 0)
			refactor(coder);
	}
}

int	initialize_coder(t_coder *coder)
{
	int	i;	

	if(pthread_mutex_init(&coder->coder_mutex, NULL) != 0)
		return(1);

	if(pthread_create(&coder->thread, NULL, (void *)coder_routine, (void *)coder) != 0)
		return(1);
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

	i = 0;
	//printf("numbers: %d\n", simulation->data.number_of_coders);
	simulation->coders = malloc(sizeof(t_coder) * simulation->data.number_of_coders);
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
	int number_of_coders;

	number_of_coders = simulation->data.number_of_coders;
	i = 0;
	while (i < number_of_coders)
	{
		if (simulation->coders[i].compile_number < simulation->data.compiles_required)
			return (0);
		i++;
	}
	return (1);
}

int	check_dead_coder(t_simulation *simulation)
{
	int i;
	int number_of_coders;

	i = 0;
	number_of_coders = simulation->data.number_of_coders;
	while (i < number_of_coders)
	{

		if (simulation->coders[i].last_compile >= simulation->data.time_to_burnout)
			return(1);
		i++;
	}
	return (0);
}

void	wake_up_dongles(t_simulation *simulation)
{
	int	i;
	int number_of_coders;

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
	while (simulation->end_simulation == 0)
	{
		if (check_dead_coder(simulation) == 1)
		{
			pthread_mutex_lock(&simulation->end_mutex);
			simulation->end_simulation = 1;
			printf("Burned out");
			wake_up_dongles(simulation);
			pthread_mutex_unlock(&simulation->end_mutex);
		}
		if (check_coder_compiles(simulation) == 1)
		{
			pthread_mutex_lock(&simulation->end_mutex);
			simulation->end_simulation = 1;
			printf("All compilations OK");
			pthread_mutex_unlock(&simulation->end_mutex);
		}
		//pthread_cond_wait(&simulation->monitor_cond, &simulation->end_mutex);
		usleep(1000);
		//printf("b\n");
		//simulation->end_simulation++;
	}
	printf("end!");
	return (NULL);
}

int    create_simulation(t_simulation *simulation)
{
	pthread_t       monitor_thread;
	int				res;
	void			*monitor_result;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	simulation->end_simulation = 0;
	simulation->initial_time = (tv.tv_sec * 1000 + tv.tv_usec/1000);
	pthread_mutex_init(&simulation->end_mutex, NULL);
	pthread_cond_init(&simulation->monitor_cond, NULL);
	create_dongles(simulation);
	
	res = create_coders(simulation);
	pthread_create(&monitor_thread, NULL, monitor_routine, (void *)simulation);
	printf("res: %d\n", res);
	destroy_coders(simulation);
	pthread_join(monitor_thread, monitor_result);
	pthread_cond_destroy(&simulation->monitor_cond);
	pthread_mutex_destroy(&simulation->end_mutex);
	printf("d\n");
	return (0);
}
/*
int main(void)
{
	t_simulation    simulation;
	
	if (create_simulation(&simulation) != 0)
	return (1);
	
	return (0);
}
*/
