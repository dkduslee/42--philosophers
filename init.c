/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 20:00:41 by aylee             #+#    #+#             */
/*   Updated: 2026/02/04 13:21:36 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	arg_init(t_arg *arg, int ac, char **av)
{
	arg->philo_num = ft_atoi(av[1]);
	arg->life_time = ft_atoi(av[2]);
	arg->eat_time = ft_atoi(av[3]);
	arg->sleep_time = ft_atoi(av[4]);
	arg->eat_philo = 0;
	arg->flag = 0;
	arg->start_time = get_time();
	if (!arg->philo_num || !arg->life_time || \
		!arg->eat_time || !arg->sleep_time)
		return (1);
	if (ac == 6)
	{
		arg->eat_num = ft_atoi(av[5]);
		if (arg->eat_num <= 0)
			return (1);
	}
	else
		arg->eat_num = 0;
	if (mutex_init(arg))
		return (1);
	return (0);
}

int	mutex_init(t_arg *arg)
{
	int	i;

	i = 0;
	if (pthread_mutex_init(&(arg->print_m), NULL))
		return (1);
	if (pthread_mutex_init(&(arg->flag_m), NULL))
		return (1);
	if (pthread_mutex_init(&(arg->eat_philo_m), NULL))
		return (1);
	arg->forks = malloc(sizeof(pthread_mutex_t) * arg->philo_num);
	if (!arg->forks)
		return (1);
	while (i < arg->philo_num)
	{
		if (pthread_mutex_init(&(arg->forks[i]), NULL))
			return (1);
		i++;
	}
	return (0);
}

int	philo_init(t_philo **philo, t_arg *arg)
{
	int	i;

	i = 0;
	*philo = malloc(sizeof(t_philo) * arg->philo_num);
	if (!philo)
		return (1);
	while (i < arg->philo_num)
	{
		(*philo)[i].arg = arg;
		(*philo)[i].id = i;
		(*philo)[i].eat_count = 0;
		(*philo)[i].left = i;
		(*philo)[i].right = (i + 1) % arg->philo_num;
		if (pthread_mutex_init(&(*philo)[i].eat_count_m, NULL))
			return (1);
		if (pthread_mutex_init(&(*philo)[i++].last_eat_m, NULL))
			return (1);
	}
	return (0);
}

int	monitor_init(t_monitor *monitor, t_philo *philo, t_arg *arg)
{
	monitor->philo = philo;
	monitor->arg = arg;
	if (!monitor->philo || !monitor->arg)
		return (1);
	return (0);
}
