/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 16:57:29 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 17:13:47 by iel-ouar         ###   ########.fr       */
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

void	reset_data(t_data *data)
{
	int	i;

	data->number_eaters = 0;
	pthread_mutex_lock(&data->mutex_type_turn);
	data->type_turn = !data->type_turn;
	pthread_mutex_unlock(&data->mutex_type_turn);
	i = 0;
	while (i < data->number_of_philos)
	{
		pthread_mutex_lock(&data->philos[i].mutex_already_eat);
		data->philos[i].already_eat = 0;
		pthread_mutex_unlock(&data->philos[i].mutex_already_eat);
		i++;
	}
}

void	check_forks(t_data *data)
{
	int	nbr;
	int	type;

	pthread_mutex_lock(&data->mutex_type_turn);
	type = data->type_turn;
	pthread_mutex_unlock(&data->mutex_type_turn);
	if (type == 0)
		nbr = data->number_of_philos / 2;
	else
		nbr = (data->number_of_philos + 1) / 2;
	pthread_mutex_lock(&data->mutex_eaters);
	if (nbr == data->number_eaters)
		reset_data(data);
	pthread_mutex_unlock(&data->mutex_eaters);
}

void	init_odd_turn(t_data *data)
{
	pthread_mutex_lock(&data->mutex_type_turn);
	data->type_turn = 0;
	pthread_mutex_unlock(&data->mutex_type_turn);
}

void	declare_monitor_ready(t_data *data)
{
	pthread_mutex_lock(&data->mutex_monitor_work);
	data->start_time = get_time_ms();
	data->monitor_work = 1;
	pthread_mutex_unlock(&data->mutex_monitor_work);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	init_odd_turn(data);
	declare_monitor_ready(data);
	while (1)
	{
		check_forks(data);
		i = 0;
		while (i < data->number_of_philos)
		{
			if (check_full(data) || check_eats(&data->philos[i]))
				return (NULL);
			i++;
		}
		usleep(100);
	}
	return (NULL);
}

