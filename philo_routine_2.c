/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:19:11 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 17:21:27 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	eat(t_philo *philo)
{
	int death;

	if (check_death(philo->data))
		return (0);
	pthread_mutex_lock(&philo->mutex_last_meal);
	philo->last_meal = get_current_time(philo->data);
	pthread_mutex_unlock(&philo->mutex_last_meal);
	pthread_mutex_lock(&philo->data->mutex_print_msg);
	pthread_mutex_lock(&philo->data->mutex_death);
	death = philo->data->death;
	pthread_mutex_unlock(&philo->data->mutex_death);
	if (!death)
		printf("%d %d is eating\n",
				get_current_time(philo->data), philo->philo_id);
	pthread_mutex_unlock(&philo->data->mutex_print_msg);
	ft_usleep(philo->data->time_to_eat);
	release_forks(philo);
	return (1);
}

int	sleep_(t_philo *philo)
{
	int	death;
	
	if (check_death(philo->data))
		return (0);
	pthread_mutex_lock(&philo->data->mutex_print_msg);
	pthread_mutex_lock(&philo->data->mutex_death);
	death = philo->data->death;
	pthread_mutex_unlock(&philo->data->mutex_death);
	if (!death)
		printf("%d %d is sleeping\n",
				get_current_time(philo->data), philo->philo_id);
	pthread_mutex_unlock(&philo->data->mutex_print_msg);
	ft_usleep(philo->data->time_to_sleep);
	return (1);
}

int	think(t_philo *philo)
{
	int	death;
	
	if (check_death(philo->data))
		return (0);
	pthread_mutex_lock(&philo->data->mutex_print_msg);
	pthread_mutex_lock(&philo->data->mutex_death);
	death = philo->data->death;
	pthread_mutex_unlock(&philo->data->mutex_death);
	if (!death)
		printf("%d %d is thinking\n",
				get_current_time(philo->data), philo->philo_id);
	pthread_mutex_unlock(&philo->data->mutex_print_msg);
	return (1);
}

int	take_forks(t_philo *philo)
{
	if (philo->data->number_of_philos % 2 && philo->philo_id == 1)
		usleep(1000);
	if (!take_fork(philo, philo->right_fork) || !take_fork(philo, philo->left_fork))
		return (0);
	return (1);
}

int	start_meals(t_philo *philo)
{
	if (!take_forks(philo) || !eat(philo) || !sleep_(philo) || !think(philo))
		return (0);
	return (1);
}
