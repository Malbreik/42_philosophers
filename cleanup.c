/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 11:22:56 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	destroy_philos(t_data *d)
{
	int	i;

	if (d->philos)
	{
		i = 0;
		while (i < d->number_of_philosophers)
		{
			pthread_mutex_destroy(&d->philos[i].philo_mtx);
			i++;
		}
		free(d->philos);
		d->philos = NULL;
	}
}

static void	destroy_forks(t_data *d)
{
	int	i;

	if (d->forks)
	{
		i = 0;
		while (i < d->number_of_philosophers)
		{
			pthread_mutex_destroy(&d->forks[i]);
			i++;
		}
		free(d->forks);
		d->forks = NULL;
	}
}

void	destroy_data(t_data *d)
{
	destroy_philos(d);
	destroy_forks(d);
	pthread_mutex_destroy(&d->state_mtx);
	pthread_mutex_destroy(&d->print_mtx);
	if (d->threads)
	{
		free(d->threads);
		d->threads = NULL;
	}
}
