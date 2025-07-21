/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 15:31:11 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/21 20:47:00 by iel-ouar         ###   ########.fr       */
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
	int				start_time;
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


#endif