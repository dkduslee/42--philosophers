/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 20:00:33 by aylee             #+#    #+#             */
/*   Updated: 2026/02/04 13:37:38 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_death(t_arg *arg, t_philo *philo)
{
	long long	last_time;
	int			i;

	i = 0;
	while (i < arg->philo_num)
	{
		pthread_mutex_lock(&(philo[i].last_eat_m));
		last_time = philo[i].last_eat;
		pthread_mutex_unlock(&(philo[i].last_eat_m));
		if ((get_time() - last_time) >= arg->life_time)
			return (print_msg(&philo[i], "\033[1;31mis dead.\033[0m"), 1);
		i++;
	}
	return (0);
}

void	*monitoring(void *moni)
{
	t_arg		*arg;
	t_philo		*philo;
	t_monitor	*monitor;

	monitor = moni;
	arg = monitor->arg;
	philo = monitor->philo;
	while (!check_philo_finish(arg))
	{
		if (check_death(arg, philo))
		{
			change_flag(arg);
			return (0);
		}
		pthread_mutex_lock(&(arg->eat_philo_m));
		if (arg->eat_num != 0 && arg->eat_philo >= arg->philo_num)
		{
			pthread_mutex_unlock(&(arg->eat_philo_m));
			change_flag(arg);
			return (0);
		}
		pthread_mutex_unlock(&(arg->eat_philo_m));
		usleep(500);
	}
	return (0);
}

int	check_philo_finish(t_arg *arg)
{
	int	result;

	result = 0;
	pthread_mutex_lock(&(arg->flag_m));
	if (arg->flag)
		result = 1;
	pthread_mutex_unlock(&(arg->flag_m));
	return (result);
}

void	change_flag(t_arg *arg)
{
	pthread_mutex_lock(&(arg->flag_m));
	arg->flag = 1;
	pthread_mutex_unlock(&(arg->flag_m));
}

int	ft_atoi(const char *str)
{
	long long int	sign;
	long long int	value;

	sign = 1;
	value = 0;
	while ((*str >= 8 && *str <= 13) || *str == ' ')
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign *= -1;
		str++;
	}
	while (*str >= 48 && *str <= 57)
	{
		value *= 10;
		value += *str - 48;
		str++;
	}
	return (value * sign);
}
