/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 12:53:03 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}

void	print_error(char *str)
{
	write(2, "Error: ", 7);
	write(2, str, ft_strlen(str));
}

int	is_simulation_over(t_data *d)
{
	int	stopped;

	pthread_mutex_lock(&d->state_mtx);
	stopped = d->stop;
	pthread_mutex_unlock(&d->state_mtx);
	return (stopped);
}

static void	print_death_msg(t_philo *p, long long current_time)
{
	pthread_mutex_lock(&p->data->print_mtx);
	pthread_mutex_lock(&p->data->state_mtx);
	if (!p->data->stop)
	{
		printf("%lld %d died\n", current_time - p->data->start_time, p->id);
		p->data->stop = 1;
	}
	pthread_mutex_unlock(&p->data->state_mtx);
	pthread_mutex_unlock(&p->data->print_mtx);
}

int	check_philosopher_death(t_philo *p)
{
	long long	current_time;
	long long	last_meal;
	long long	time_since_meal;
	int			is_dead;
	int			meals_complete;

	current_time = get_time();
	pthread_mutex_lock(&p->philo_mtx);
	last_meal = p->last_meal_time;
	meals_complete = (p->data->num_meals != -1
			&& p->meals_eaten >= p->data->num_meals);
	pthread_mutex_unlock(&p->philo_mtx);
	if (meals_complete)
		return (0);
	time_since_meal = current_time - last_meal;
	is_dead = (time_since_meal > p->data->time_to_die);
	if (is_dead)
	{
		print_death_msg(p, current_time);
		return (1);
	}
	return (0);
}
