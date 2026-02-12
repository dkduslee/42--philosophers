/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 20:00:47 by aylee             #+#    #+#             */
/*   Updated: 2026/02/03 17:35:50 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_msg(t_philo *philo, char *msg)
{
	t_arg	*arg;

	arg = philo->arg;
	pthread_mutex_lock(&(arg->print_m));
	if (check_philo_finish(philo->arg) != 1)
		printf("%lld %d %s \n", get_time() - (arg->start_time), \
		philo->id + 1, msg);
	pthread_mutex_unlock(&(arg->print_m));
}

int	print_error(char *msg)
{
	printf("%s", msg);
	return (1);
}
