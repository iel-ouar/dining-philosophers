/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_and_intilal_data.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 16:57:49 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 17:06:53 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

t_fork	*initial_forks_data(t_data *data)
{
	t_fork	*forks;
	int		i;

	i = 0;
	forks = ft_calloc(sizeof(t_fork) * data->number_of_philos);
	if (!forks)
		return (NULL);
	while (i < data->number_of_philos)
	{
		forks[i].fork_id = i;
		pthread_mutex_init(&forks[i].fork_mutex, NULL);
		i++;
	}
	return (forks);
}

t_philo	*initial_philos_data(t_data *data)
{
	int		i;
	t_philo	*philos;

	i = 0;
	philos = ft_calloc(sizeof(t_philo) * data->number_of_philos);
	if (!philos)
		return (NULL);
	while (i < data->number_of_philos)
	{
		philos[i].data = data;
		philos[i].philo_id = i + 1;
		philos[i].right_fork = &data->forks[(i + 1) % data->number_of_philos];
		if (data->number_of_philos > 1)
			philos[i].left_fork = &data->forks[i];
		philos[i].meals = data->number_of_meals;
		pthread_mutex_init(&philos[i].mutex_full, NULL);
		pthread_mutex_init(&philos[i].mutex_already_eat, NULL);
		pthread_mutex_init(&philos[i].mutex_last_meal, NULL);
		i++;
	}
	return (philos);
}

int	initial_data(t_data *data, char **av, int ac)
{
	data->number_of_philos = ft_atoi(av[0]);
	data->time_to_die = ft_atoi(av[1]);
	data->time_to_eat = ft_atoi(av[2]);
	data->time_to_sleep = ft_atoi(av[3]);
	if (ac == 6)
		data->number_of_meals = ft_atoi(av[4]);
	else
		data->number_of_meals = -1;
	data->forks = initial_forks_data(data);
	if (!data->forks)
		return (-1);
	data->philos = initial_philos_data(data);
	if (!data->philos)
		return (-1);
	pthread_mutex_init(&data->mutex_death, NULL);
	pthread_mutex_init(&data->mutex_eaters, NULL);
	pthread_mutex_init(&data->mutex_monitor_work, NULL);
	pthread_mutex_init(&data->mutex_print_msg, NULL);
	pthread_mutex_init(&data->mutex_type_turn, NULL);
	return (0);
}

int	check_nbrs(char *s)
{
	int	i;

	i = 0;
	if (s[i] == '+')
	{
		i++;
		if (!ft_isdigit(s[i]))
			return (1);
	}
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (1);
		i++;
	}
	return (0);
}

int	pars_arg(char **av)
{
	int	i;

	i = 0;
	while (av[i])
	{
		if (check_nbrs(av[i]))
			return (-1);
		if (ft_atoi_check(av[i]))
			return (-1);
		i++;
	}
	return (0);
}
