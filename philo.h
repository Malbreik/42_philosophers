/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 12:53:03 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>

# define THINKING 0
# define EATING 1
# define SLEEPING 2
# define DEAD 3

# define SUCCESS 1
# define FAILURE 0

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal_time;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	philo_mtx;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				number_of_philosophers;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				num_meals;
	long long		start_time;
	int				stop;
	t_philo			*philos;
	pthread_t		*threads;
	pthread_t		monitor_thread;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mtx;
	pthread_mutex_t	state_mtx;
}	t_data;

int			parse_args(t_data *d, int argc, char **argv);
int			ft_atoi_philo(const char *str);
int			init_data(t_data *d);
void		destroy_data(t_data *d);
int			init_philosophers(t_data *d);
void		init_meal_times(t_data *d);

int			start_threads(t_data *d);
void		join_threads(t_data *d);
void		*philosopher_routine(void *arg);
void		*monitor_routine(void *arg);

int			think(t_philo *p);
int			take_forks(t_philo *p);
int			eat(t_philo *p);
void		release_forks(t_philo *p);
int			philo_sleep(t_philo *p);

long long	get_time(void);
void		precise_sleep(long long ms);
void		print_status(t_philo *p, char *status);
void		print_error(char *str);
int			is_simulation_over(t_data *d);
int			check_philosopher_death(t_philo *p);

#endif
