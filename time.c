/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 14:23:55 by aylee             #+#    #+#             */
/*   Updated: 2026/02/04 15:00:49 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	time_pass(long long wait_time, t_arg *arg)
{
	long long	start;
	long long	current;

	start = get_time();
	while (!check_philo_finish(arg))
	{
		current = get_time();
		if (current - start >= wait_time)
			break ;
		usleep(10);
	}
}

long long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000 + time.tv_usec / 1000);
}
