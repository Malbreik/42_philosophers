/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 11:22:56 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_forks(t_data *d)
{
	int	i;

	d->forks = malloc(sizeof(pthread_mutex_t) * d->number_of_philosophers);
	if (!d->forks)
		return (FAILURE);
	i = 0;
	while (i < d->number_of_philosophers)
	{
		if (pthread_mutex_init(&d->forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&d->forks[i]);
			free(d->forks);
			d->forks = NULL;
			return (FAILURE);
		}
		i++;
	}
	return (SUCCESS);
}

static int	init_shared_mutexes(t_data *d)
{
	if (pthread_mutex_init(&d->print_mtx, NULL) != 0)
		return (FAILURE);
	if (pthread_mutex_init(&d->state_mtx, NULL) != 0)
	{
		pthread_mutex_destroy(&d->print_mtx);
		return (FAILURE);
	}
	return (SUCCESS);
}

int	init_data(t_data *d)
{
	if (!init_shared_mutexes(d))
		return (FAILURE);
	if (!init_forks(d))
	{
		pthread_mutex_destroy(&d->print_mtx);
		pthread_mutex_destroy(&d->state_mtx);
		return (FAILURE);
	}
	if (!init_philosophers(d))
	{
		destroy_data(d);
		return (FAILURE);
	}
	d->threads = malloc(sizeof(pthread_t) * d->number_of_philosophers);
	if (!d->threads)
	{
		destroy_data(d);
		return (FAILURE);
	}
	d->stop = 0;
	d->start_time = get_time();
	init_meal_times(d);
	return (SUCCESS);
}
