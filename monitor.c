/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 12:53:03 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_all_fed(t_data *d)
{
	int	i;
	int	all_fed;

	if (d->num_meals == -1)
		return (0);
	all_fed = 1;
	i = 0;
	while (i < d->number_of_philosophers)
	{
		pthread_mutex_lock(&d->philos[i].philo_mtx);
		if (d->philos[i].meals_eaten < d->num_meals)
			all_fed = 0;
		pthread_mutex_unlock(&d->philos[i].philo_mtx);
		i++;
	}
	return (all_fed);
}

static int	monitor_loop(t_data *d)
{
	int	i;

	if (check_all_fed(d))
	{
		pthread_mutex_lock(&d->state_mtx);
		d->stop = 1;
		pthread_mutex_unlock(&d->state_mtx);
		return (1);
	}
	i = 0;
	while (i < d->number_of_philosophers)
	{
		if (check_philosopher_death(&d->philos[i]))
		{
			pthread_mutex_lock(&d->state_mtx);
			d->stop = 1;
			pthread_mutex_unlock(&d->state_mtx);
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data	*d;

	d = (t_data *)arg;
	usleep(100);
	while (!is_simulation_over(d))
	{
		if (monitor_loop(d))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}
