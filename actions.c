/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 12:53:03 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	think(t_philo *p)
{
	long long	time_since_last_meal;
	long long	current_time;

	if (is_simulation_over(p->data))
		return (FAILURE);
	print_status(p, "is thinking");
	current_time = get_time();
	pthread_mutex_lock(&p->philo_mtx);
	time_since_last_meal = current_time - p->last_meal_time;
	pthread_mutex_unlock(&p->philo_mtx);
	if (p->data->number_of_philosophers > 1
		&& time_since_last_meal < (p->data->time_to_die
			- p->data->time_to_eat - 10))
		usleep(100);
	return (SUCCESS);
}

int	take_forks(t_philo *p)
{
	if (is_simulation_over(p->data))
		return (FAILURE);
	pthread_mutex_lock(p->left_fork);
	if (is_simulation_over(p->data))
	{
		pthread_mutex_unlock(p->left_fork);
		return (FAILURE);
	}
	print_status(p, "has taken a fork");
	pthread_mutex_lock(p->right_fork);
	if (is_simulation_over(p->data))
	{
		pthread_mutex_unlock(p->right_fork);
		pthread_mutex_unlock(p->left_fork);
		return (FAILURE);
	}
	print_status(p, "has taken a fork");
	return (SUCCESS);
}

static void	update_meal_time(t_philo *p, long long eat_start)
{
	pthread_mutex_lock(&p->philo_mtx);
	p->last_meal_time = eat_start;
	pthread_mutex_unlock(&p->philo_mtx);
}

static void	increment_meals(t_philo *p)
{
	pthread_mutex_lock(&p->philo_mtx);
	p->meals_eaten++;
	pthread_mutex_unlock(&p->philo_mtx);
}

int	eat(t_philo *p)
{
	long long	eat_start;
	int			meals_complete;

	if (is_simulation_over(p->data))
		return (FAILURE);
	pthread_mutex_lock(&p->philo_mtx);
	meals_complete = (p->data->num_meals != -1
			&& p->meals_eaten >= p->data->num_meals);
	pthread_mutex_unlock(&p->philo_mtx);
	if (meals_complete)
		return (FAILURE);
	eat_start = get_time();
	update_meal_time(p, eat_start);
	print_status(p, "is eating");
	while (get_time() - eat_start < p->data->time_to_eat)
	{
		if (is_simulation_over(p->data))
			return (FAILURE);
		usleep(500);
	}
	increment_meals(p);
	return (SUCCESS);
}
