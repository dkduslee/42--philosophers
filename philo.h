/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylee <aylee@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 20:00:50 by aylee             #+#    #+#             */
/*   Updated: 2026/02/04 14:26:13 by aylee            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

typedef struct s_arg
{
	int				philo_num;
	int				life_time;
	int				eat_time;
	int				sleep_time;
	int				eat_num;
	int				eat_philo;
	long long		start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_m;
	pthread_mutex_t	flag_m;
	pthread_mutex_t	eat_philo_m;
	int				flag;
	int				monitor;
}	t_arg;

typedef struct s_philo
{
	int				id;
	int				eat_count;
	int				left;
	int				right;
	long long		last_eat;
	pthread_mutex_t	last_eat_m;
	pthread_mutex_t	eat_count_m;
	pthread_t		thread;
	t_arg			*arg;
}	t_philo;

typedef struct s_monitor
{
	pthread_t	thread;
	t_arg		*arg;
	t_philo		*philo;
}	t_monitor;

void		time_pass(long long wait_time, t_arg *arg);
long long	get_time(void);
int			check_philo_finish(t_arg *arg);

void		philo_sleep(t_arg *arg, t_philo *philo);
void		philo_eating_right(t_arg *arg, t_philo *philo);
void		philo_eating_left(t_arg *arg, t_philo *philo);
void		philo_only_one(t_arg *arg, t_philo *philo);

int			arg_init(t_arg *arg, int ac, char **av);
int			mutex_init(t_arg *arg);
int			philo_init(t_philo **philo, t_arg *arg);
int			monitor_init(t_monitor *monitor, t_philo *philo, t_arg *arg);

void		*monitoring(void *moni);
void		change_flag(t_arg *arg);
int			ft_atoi(const char *str);

void		print_msg(t_philo *philo, char *msg);
int			print_error(char *msg);

void		*philo_routine(void *philo);
void		destroy_and_free(t_arg *arg, t_philo *philo);
int			make_philothread(t_philo *philo, t_arg *arg);
int			make_monitorthread(t_monitor *monitor);

#endif