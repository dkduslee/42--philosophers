/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 20:00:43 by aylee             #+#    #+#             */
/*   Updated: 2026/02/03 17:36:39 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_arg		arg;
	t_philo		*philo;

	if (ac != 5 && ac != 6)
		return (print_error("input error \n"));
	memset(&arg, 0, sizeof(t_arg));
	if (arg_init(&arg, ac, av))
		return (print_error("init error \n"));
	if (philo_init(&(philo), &arg))
		return (print_error("init error \n"));
	if (make_philothread(philo, &arg))
		return (print_error("start error \n"));
}
