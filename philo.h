/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 15:31:11 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 18:02:48 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <stdbool.h>
# include <sys/time.h>
# include <limits.h>


typedef struct s_fork	t_fork;
typedef struct s_data	t_data;
typedef struct s_philo	t_philo;

typedef struct s_fork
{
	int				fork_id;
	pthread_mutex_t	fork_mutex;
	bool			used;
}	t_fork;

typedef struct s_philo
{
	t_data			*data;
	pthread_t		philo_thread_id;
	int				philo_id;
	t_fork			*right_fork;
	t_fork			*left_fork;
	pthread_mutex_t	mutex_full;
	int				full;
	pthread_mutex_t	mutex_already_eat;
	int				already_eat;
	pthread_mutex_t	mutex_last_meal;
	int				last_meal;
	int				meals;
}	t_philo;


typedef struct s_data
{
	int				number_of_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				number_of_meals;
	long			start_time;
	t_philo 		*philos;
	t_fork			*forks;
	pthread_t		monitor;
	int				monitor_work;
	pthread_mutex_t	mutex_monitor_work;
	int				death;
	pthread_mutex_t	mutex_death;
	int				number_eaters;
	pthread_mutex_t	mutex_eaters;
	int				type_turn;
	pthread_mutex_t	mutex_type_turn;
	pthread_mutex_t	mutex_print_msg;
}	t_data;

//tools
void	ft_bzero(void *s, size_t n);
int		ft_atoi_check(char *str);
int		ft_atoi(char *str);
int		ft_isdigit(int c);
int		ft_strlen(char *s);
void	error_case(char *str);
void	*ft_calloc(int size);
void	ft_usleep(size_t ms);
int		get_current_time(t_data *data);
long	get_time_ms(void);
int		check_death(t_data *data);
int		turn_philo(t_data *data);
int		already_eat(t_philo *philo);
int		turn_check(t_philo *philo);


// monitor
void	*monitor_routine(void *arg);
void	wait_monitor_start(t_data *data);
int		check_eats(t_philo *philo);
int		check_full(t_data *data);

//philo_routine
void	*philo_routine(void *arg);
int		start_meals(t_philo *philo);
int		take_fork(t_philo *philo, t_fork *fork);
void	release_forks(t_philo *philo);

// create_thread
int		create_threads(t_data *data);
int		join_threads(t_data *data);
int		start_eat(t_data *data);
int		initial_data(t_data *data, char **av, int ac);
int		pars_arg(char **av);

//clean
void	clean_work(t_data *data);

#endif