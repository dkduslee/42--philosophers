/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 20:00:38 by aylee             #+#    #+#             */
/*   Updated: 2026/02/04 14:26:17 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_routine(void *philo)
{
	t_arg	*arg;
	t_philo	*run_philo;

	run_philo = philo;
	arg = run_philo->arg;
	if (run_philo->id % 2 == 1)
		time_pass(arg->eat_time / 2, arg);
	while (!check_philo_finish(arg))
	{
		if (run_philo->id % 2 == 0)
			philo_eating_right(arg, run_philo);
		else
			philo_eating_left(arg, run_philo);
		if (run_philo->eat_count == arg->eat_num)
		{
			pthread_mutex_lock(&(arg->eat_philo_m));
			arg->eat_philo += 1;
			pthread_mutex_unlock(&(arg->eat_philo_m));
			break ;
		}
		philo_sleep(arg, run_philo);
	}
	return (0);
}

void	philo_sleep(t_arg *arg, t_philo *philo)
{
	print_msg(philo, "is sleeping.");
	time_pass(arg->sleep_time, arg);
	print_msg(philo, "is thinking.");
	usleep(100);
}

void	philo_eating_right(t_arg *arg, t_philo *philo)
{
	if (arg->philo_num == 1)
		philo_only_one(arg, philo);
	else
	{
		pthread_mutex_lock(&(arg->forks[philo->right]));
		print_msg(philo, "has taken a fork.");
		pthread_mutex_lock(&(arg->forks[philo->left]));
		print_msg(philo, "has taken a other fork.");
		pthread_mutex_lock(&(philo->last_eat_m));
		philo->last_eat = get_time();
		pthread_mutex_unlock(&(philo->last_eat_m));
		print_msg(philo, "is eating.");
		pthread_mutex_lock(&(philo->eat_count_m));
		philo->eat_count += 1;
		pthread_mutex_unlock(&(philo->eat_count_m));
		time_pass(arg->eat_time, arg);
		pthread_mutex_unlock(&(arg->forks[philo->left]));
		pthread_mutex_unlock(&(arg->forks[philo->right]));
	}
}

void	philo_eating_left(t_arg *arg, t_philo *philo)
{
	if (arg->philo_num == 1)
		philo_only_one(arg, philo);
	else
	{
		pthread_mutex_lock(&(arg->forks[philo->left]));
		print_msg(philo, "has taken a fork.");
		pthread_mutex_lock(&(arg->forks[philo->right]));
		print_msg(philo, "has taken a other fork.");
		pthread_mutex_lock(&(philo->last_eat_m));
		philo->last_eat = get_time();
		pthread_mutex_unlock(&(philo->last_eat_m));
		print_msg(philo, "is eating.");
		pthread_mutex_lock(&(philo->eat_count_m));
		philo->eat_count += 1;
		pthread_mutex_unlock(&(philo->eat_count_m));
		time_pass(arg->eat_time, arg);
		pthread_mutex_unlock(&(arg->forks[philo->right]));
		pthread_mutex_unlock(&(arg->forks[philo->left]));
	}
}

void	philo_only_one(t_arg *arg, t_philo *philo)
{
	pthread_mutex_lock(&(arg->forks[philo->right]));
	print_msg(philo, "has taken a fork.");
	time_pass(arg->life_time, arg);
	pthread_mutex_unlock(&(arg->forks[philo->right]));
	time_pass(arg->sleep_time, arg);
}
