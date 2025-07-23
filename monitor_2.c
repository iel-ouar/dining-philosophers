/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:14:17 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 18:07:58 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	wait_monitor_start(t_data *data)
{
	while (1)
	{
		pthread_mutex_lock(&data->mutex_monitor_work);
		if (data->monitor_work)
		{
			pthread_mutex_unlock(&data->mutex_monitor_work);
			break ;
		}
		pthread_mutex_unlock(&data->mutex_monitor_work);
		usleep(100);
	}
}

int	check_full(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = 0;
	philo = data->philos;
	while (i < data->number_of_philos)
	{
		pthread_mutex_lock(&philo[i].mutex_full);
		if (!philo[i].full)
		{
			pthread_mutex_unlock(&philo[i].mutex_full);
			return (0);
		}
		pthread_mutex_unlock(&philo[i].mutex_full);
		i++;
	}
	return (1);
}

int	check_eats(t_philo *philo)
{
	int	full;
	int	time_to_die;
	int	last_meal;

	pthread_mutex_lock(&philo->mutex_full);
	full = philo->full;
	pthread_mutex_unlock(&philo->mutex_full);
	if (full)
		return (0);
	time_to_die = philo->data->time_to_die;
	pthread_mutex_lock(&philo->mutex_last_meal);
	last_meal = philo->last_meal;
	pthread_mutex_unlock(&philo->mutex_last_meal);
	if (get_current_time(philo->data) - last_meal > time_to_die)
	{
		pthread_mutex_lock(&philo->data->mutex_death);
		philo->data->death = 1;
		pthread_mutex_unlock(&philo->data->mutex_death);
		ft_usleep(1);
		pthread_mutex_lock(&philo->data->mutex_print_msg);
		printf("%d %d died\n", get_current_time(philo->data), philo->philo_id);
		pthread_mutex_unlock(&philo->data->mutex_print_msg);
		return (1);
	}
	return (0);
}
