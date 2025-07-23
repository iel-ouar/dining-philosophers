/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_threads.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:24:01 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 18:11:08 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	clean_work(t_data *data)
{
	if (data->philos)
	{
		free(data->philos);
		data->philos = NULL;
	}
	if (data->forks)
	{
		free(data->forks);
		data->forks = NULL;
	}
	pthread_mutex_destroy(&data->mutex_death);
	pthread_mutex_destroy(&data->mutex_eaters);
	pthread_mutex_destroy(&data->mutex_monitor_work);
	pthread_mutex_destroy(&data->mutex_print_msg);
	pthread_mutex_destroy(&data->mutex_type_turn);
	data = NULL;
}

int	create_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philos)
	{
		if (pthread_create(&data->philos[i].philo_thread_id,
				NULL, philo_routine, &data->philos[i]))
			return (-1);
		i++;
	}
	if (data->number_of_philos && pthread_create(&data->monitor,
			NULL, monitor_routine, data))
		return (-1);
	return (0);
}

int	join_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philos)
	{
		if (pthread_join(data->philos[i].philo_thread_id, NULL))
			return (-1);
		i++;
	}
	if (pthread_join(data->monitor, NULL))
		return (-1);
	return (0);
}

int	start_eat(t_data *data)
{
	if (create_threads(data) == -1)
		return (-1);
	if (join_threads(data) == -1)
		return (-1);
	return (0);
}
