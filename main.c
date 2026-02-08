/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 12:53:03 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <string.h>

int	main(int argc, char **argv)
{
	t_data	data;

	if (!parse_args(&data, argc, argv))
	{
		print_error("Usage: ./philo number_of_philosophers time_to_die ");
		print_error("time_to_eat time_to_sleep [num_meals]\n");
		return (1);
	}
	if (!init_data(&data))
	{
		print_error("Failed to initialize data\n");
		return (1);
	}
	if (!start_threads(&data))
	{
		destroy_data(&data);
		return (1);
	}
	join_threads(&data);
	destroy_data(&data);
	return (0);
}
