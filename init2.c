/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 11:22:56 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	assign_forks(t_data *d, int i)
{
	if (i == d->number_of_philosophers - 1)
	{
		d->philos[i].left_fork = &d->forks[0];
		d->philos[i].right_fork = &d->forks[i];
	}
	else
	{
		d->philos[i].left_fork = &d->forks[i];
		d->philos[i].right_fork = &d->forks[i + 1];
	}
}

static int	init_philo_mutex(t_data *d, int i)
{
	if (pthread_mutex_init(&d->philos[i].philo_mtx, NULL) != 0)
	{
		while (--i >= 0)
			pthread_mutex_destroy(&d->philos[i].philo_mtx);
		free(d->philos);
		d->philos = NULL;
		return (FAILURE);
	}
	return (SUCCESS);
}

int	init_philosophers(t_data *d)
{
	int	i;

	d->philos = malloc(sizeof(t_philo) * d->number_of_philosophers);
	if (!d->philos)
		return (FAILURE);
	i = 0;
	while (i < d->number_of_philosophers)
	{
		d->philos[i].id = i + 1;
		d->philos[i].meals_eaten = 0;
		d->philos[i].last_meal_time = 0;
		d->philos[i].data = d;
		assign_forks(d, i);
		if (!init_philo_mutex(d, i))
			return (FAILURE);
		i++;
	}
	return (SUCCESS);
}

void	init_meal_times(t_data *d)
{
	int	i;

	i = 0;
	while (i < d->number_of_philosophers)
	{
		d->philos[i].last_meal_time = d->start_time;
		i++;
	}
}
