/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 15:30:56 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/15 14:42:29 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(char *str)
{
	int	i;
	int	sing;
	int	n;

	n = 0;
	sing = 1;
	i = 0;
	while (str[i] && ((str[i] >= 9 && str[i] <= 13) || str[i] == 32))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sing = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = n * 10 + str[i] - '0';
		i++;
	}
	return (n * sing);
}

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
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

int	ft_atoi_check(char *str)
{
	long	i;
	int		sing;
	long	n;

	n = 0;
	sing = 1;
	i = 0;
	while (str[i] && ((str[i] >= 9 && str[i] <= 13) || str[i] == 32))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sing = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = n * 10 + str[i] - '0';
		if ((sing == -1 && (-n) < (-2147483648))
			|| (sing == 1 && n > 2147483647))
			return (1);
		i++;
	}
	return (0);
}

void	error_case(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write (2, &str[i], 1);
		i++;
	}
	exit(1);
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

void	*ft_calloc(int size)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, size);
	return (ptr);
}

int	ft_strlen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*str;
	size_t			i;

	str = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		str[i] = '\0';
		i++;
	}
}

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
		pthread_mutex_init(&philos[i].already_eat, NULL);
		//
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
		
	return (0);
}

int	main(int ac, char **av)
{
	t_data	data;
	int		i;

	i = 1;
	if (ac < 5 || ac > 6)
		error_case("Number of argument is Incorrect\n");
	ft_bzero(&data, sizeof(data));
	if (pars_arg(av + 1) == -1)
		error_case("The type of argument is Incorrect\n");
	if (initial_data(&data, av + 1, ac) == -1)
		error_case("Error from initial data function\n");
	while (av[i])
	{
		printf("the argument number %d : %d\n", i, ft_atoi(av[i]));
		i++;
	}
	
}
