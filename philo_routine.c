/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 16:57:11 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 18:07:18 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_death(t_data *data)
{
	int	death;

	pthread_mutex_lock(&data->mutex_death);
	death = data->death;
	pthread_mutex_unlock(&data->mutex_death);
	if (death)
		return (1);
	return (0);
}

int	turn_philo(t_data *data)
{
	int	turn;

	pthread_mutex_lock(&data->mutex_type_turn);
	turn = data->type_turn;
	pthread_mutex_unlock(&data->mutex_type_turn);
	return (turn);
}

int	already_eat(t_philo *philo)
{
	int	already_eat;

	pthread_mutex_lock(&philo->mutex_already_eat);
	already_eat = philo->already_eat;
	pthread_mutex_unlock(&philo->mutex_already_eat);
	if (already_eat)
		return (1);
	return (0);
}

int	turn_check(t_philo *philo)
{
	while (!check_death(philo->data))
	{
		if (philo->philo_id % 2 == turn_philo(philo->data)
			&& !already_eat(philo))
			break ;
		usleep(100);
	}
	return (1);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;
	int		i;

	i = 0;
	philo = (t_philo *)arg;
	wait_monitor_start(philo->data);
	while (philo->meals == -1 || philo->meals > 0)
	{
		if (!turn_check(philo))
			return (NULL);
		if (!start_meals(philo))
			return (NULL);
		if (philo->meals != -1)
			philo->meals--;
	}
	pthread_mutex_lock(&philo->mutex_full);
	philo->full = 1;
	pthread_mutex_unlock(&philo->mutex_full);
	return (NULL);
}
