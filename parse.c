/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 12:53:03 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	validate_args(t_data *d, int argc)
{
	if (d->number_of_philosophers <= 0 || d->number_of_philosophers > 200)
	{
		print_error("Number of philosophers must be 1-200\n");
		return (FAILURE);
	}
	if (d->time_to_die < 60 || d->time_to_eat < 60
		|| d->time_to_sleep < 60)
	{
		print_error("All time values must be at least 60ms\n");
		return (FAILURE);
	}
	if (argc == 6 && d->num_meals <= 0)
	{
		print_error("Number of meals must be positive\n");
		return (FAILURE);
	}
	if (d->time_to_die < d->time_to_eat)
		print_error("Warning: time_to_die < time_to_eat\n");
	return (SUCCESS);
}

int	parse_args(t_data *d, int argc, char **argv)
{
	if (argc < 5 || argc > 6)
	{
		print_error("Wrong number of arguments\n");
		return (FAILURE);
	}
	d->number_of_philosophers = ft_atoi_philo(argv[1]);
	d->time_to_die = ft_atoi_philo(argv[2]);
	d->time_to_eat = ft_atoi_philo(argv[3]);
	d->time_to_sleep = ft_atoi_philo(argv[4]);
	if (argc == 6)
		d->num_meals = ft_atoi_philo(argv[5]);
	else
		d->num_meals = -1;
	return (validate_args(d, argc));
}
