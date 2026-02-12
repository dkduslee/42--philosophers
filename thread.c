/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 20:00:54 by aylee             #+#    #+#             */
/*   Updated: 2026/02/04 14:24:44 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy_and_free(t_arg *arg, t_philo *philo)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&(arg->eat_philo_m));
	pthread_mutex_destroy(&(arg->flag_m));
	pthread_mutex_destroy(&(arg->print_m));
	while (i < arg->philo_num)
	{
		pthread_mutex_destroy(&philo[i].eat_count_m);
		pthread_mutex_destroy(&philo[i].last_eat_m);
		pthread_mutex_destroy(&(arg->forks[i]));
		i++;
	}
	free(philo);
	free(arg->forks);
}

int	make_philothread(t_philo *philo, t_arg *arg)
{
	int			i;
	t_monitor	monitor;

	i = 0;
	while (i < arg->philo_num)
	{
		philo[i].last_eat = get_time();
		if (pthread_create(&(philo[i].thread), NULL, philo_routine, \
		&(philo[i])))
			return (1);
		i++;
	}
	monitor_init(&monitor, philo, arg);
	if (make_monitorthread(&monitor))
		return (1);
	pthread_join(monitor.thread, NULL);
	i = 0;
	while (i < arg->philo_num)
	{
		pthread_join(philo[i].thread, NULL);
		i++;
	}
	destroy_and_free(arg, philo);
	return (0);
}

int	make_monitorthread(t_monitor *monitor)
{
	if (pthread_create(&(monitor->thread), NULL, monitoring, \
	monitor))
		return (1);
	return (0);
}
