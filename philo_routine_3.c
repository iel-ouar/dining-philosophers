/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 16:58:39 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 17:22:22 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	release_forks(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->mutex_eaters);
	philo->data->number_eaters++;
	pthread_mutex_unlock(&philo->data->mutex_eaters);
	pthread_mutex_lock(&philo->right_fork->fork_mutex);
	philo->right_fork->used = 0;
	pthread_mutex_unlock(&philo->right_fork->fork_mutex);
	pthread_mutex_lock(&philo->left_fork->fork_mutex);
	philo->left_fork->used = 0;
	pthread_mutex_unlock(&philo->left_fork->fork_mutex);
	pthread_mutex_lock(&philo->mutex_already_eat);
	philo->already_eat = 1;
	pthread_mutex_unlock(&philo->mutex_already_eat);
}

int	take_fork(t_philo *philo, t_fork *fork)
{
	int	death;

	if (!fork)
		return (0);
	while (!check_death(philo->data))
	{
		pthread_mutex_lock(&fork->fork_mutex);
		if (!fork->used)
		{
			fork->used = 1;
			pthread_mutex_unlock(&fork->fork_mutex);
			pthread_mutex_lock(&philo->data->mutex_print_msg);
			pthread_mutex_lock(&philo->data->mutex_death);
			death = philo->data->death;
			pthread_mutex_unlock(&philo->data->mutex_death);
			if (!death)
				printf("%d %d has taken a fork\n",
						get_current_time(philo->data), philo->philo_id);
			pthread_mutex_unlock(&philo->data->mutex_print_msg);
			return (1);
		}
		pthread_mutex_unlock(&fork->fork_mutex);
		usleep(100);
	}
	return (0);
}

