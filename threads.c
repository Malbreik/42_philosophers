/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 11:22:56 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philosopher_routine(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	if (p->id % 2 == 0)
		usleep(100);
	while (!is_simulation_over(p->data))
	{
		if (!think(p))
			break ;
		if (!take_forks(p))
			break ;
		if (!eat(p))
		{
			release_forks(p);
			break ;
		}
		release_forks(p);
		if (!philo_sleep(p))
			break ;
	}
	return (NULL);
}

int	start_threads(t_data *d)
{
	int	i;

	i = 0;
	while (i < d->number_of_philosophers)
	{
		if (pthread_create(&d->threads[i], NULL,
				philosopher_routine, &d->philos[i]) != 0)
		{
			print_error("Failed to create philosopher thread\n");
			pthread_mutex_lock(&d->state_mtx);
			d->stop = 1;
			pthread_mutex_unlock(&d->state_mtx);
			return (FAILURE);
		}
		i++;
	}
	if (pthread_create(&d->monitor_thread, NULL, monitor_routine, d) != 0)
	{
		print_error("Failed to create monitor thread\n");
		pthread_mutex_lock(&d->state_mtx);
		d->stop = 1;
		pthread_mutex_unlock(&d->state_mtx);
		return (FAILURE);
	}
	return (SUCCESS);
}

void	join_threads(t_data *d)
{
	int	i;

	pthread_join(d->monitor_thread, NULL);
	i = 0;
	while (i < d->number_of_philosophers)
	{
		pthread_join(d->threads[i], NULL);
		i++;
	}
}
