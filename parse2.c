/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malbreik <malbreik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 00:00:00 by malbreik          #+#    #+#             */
/*   Updated: 2025/11/06 11:10:22 by malbreik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	skip_whitespace(const char *str)
{
	int	i;

	i = 0;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	return (i);
}

static int	check_sign(const char *str, int i)
{
	if (str[i] == '+')
		return (i + 1);
	else if (str[i] == '-')
		return (-1);
	return (i);
}

static int	parse_digits(const char *str, int i, long *result)
{
	if (str[i] < '0' || str[i] > '9')
		return (-1);
	while (str[i] >= '0' && str[i] <= '9')
	{
		*result = *result * 10 + (str[i] - '0');
		if (*result > 2147483647)
			return (-1);
		i++;
	}
	if (str[i] != '\0')
		return (-1);
	return (i);
}

int	ft_atoi_philo(const char *str)
{
	long	result;
	int		i;

	if (!str || !*str)
		return (-1);
	result = 0;
	i = skip_whitespace(str);
	i = check_sign(str, i);
	if (i == -1)
		return (-1);
	if (parse_digits(str, i, &result) == -1)
		return (-1);
	return ((int)result);
}
