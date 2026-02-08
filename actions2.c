/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 11:09:41 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	release_forks(t_philo *p)
{
	pthread_mutex_unlock(p->right_fork);
	pthread_mutex_unlock(p->left_fork);
}

int	philo_sleep(t_philo *p)
{
	long long	sleep_start;

	if (is_simulation_over(p->data))
		return (FAILURE);
	print_status(p, "is sleeping");
	sleep_start = get_time();
	while (get_time() - sleep_start < p->data->time_to_sleep)
	{
		if (is_simulation_over(p->data))
			return (FAILURE);
		usleep(100);
	}
	return (SUCCESS);
}
