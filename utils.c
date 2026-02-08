/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 11:10:37 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000LL + tv.tv_usec / 1000);
}

void	precise_sleep(long long ms)
{
	long long	start;

	start = get_time();
	while (get_time() - start < ms)
		usleep(500);
}

static int	check_stop_for_print(t_philo *p)
{
	int	stop;

	pthread_mutex_lock(&p->data->state_mtx);
	stop = p->data->stop;
	pthread_mutex_unlock(&p->data->state_mtx);
	return (stop);
}

void	print_status(t_philo *p, char *status)
{
	long long	timestamp;

	pthread_mutex_lock(&p->data->print_mtx);
	if (check_stop_for_print(p))
	{
		pthread_mutex_unlock(&p->data->print_mtx);
		return ;
	}
	timestamp = get_time() - p->data->start_time;
	printf("%lld %d %s\n", timestamp, p->id, status);
	pthread_mutex_unlock(&p->data->print_mtx);
}
