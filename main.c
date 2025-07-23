/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 15:30:56 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 16:10:49 by iel-ouar         ###   ########.fr       */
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


long	get_time_ms(void)
{
	struct timeval	tv;
	long			result;
	
	gettimeofday(&tv, NULL);
	result = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	return (result);
}

int	get_current_time(t_data *data)
{
	return (get_time_ms() - data->start_time);
}
void	ft_usleep(size_t ms)
{
	size_t	start;

	start = get_time_ms();
	while (get_time_ms() - start < ms)
		usleep(100);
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
		pthread_mutex_init(&philos[i].mutex_last_meal, NULL); // check why we add this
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
		if (philo->philo_id % 2 == turn_philo(philo->data) && !already_eat(philo))
			break ;
		usleep(100);
	}
	return (1);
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

int	take_forks(t_philo *philo)
{
	if (philo->data->number_of_philos % 2 && philo->philo_id == 1)
		usleep(1000);
	if (!take_fork(philo, philo->right_fork) || !take_fork(philo, philo->left_fork))
		return (0);
	return (1);
}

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

int	start_meals(t_philo *philo)
{
	if (!take_forks(philo) || !eat(philo) || !sleep_(philo) || !think(philo))
		return (0);
	return (1);
}
////////////////////////////////////////////// philo_routine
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
	pthread_mutex_unlock(&data->mutex_monitor_work); // tiiiiiiiiiiiiiiimmme or somthing /////////////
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
///////////////////////////////////////////////////// monitor function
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
	if (start_eat(&data) == -1)
		error_case("Error from Start Eat function\n");
}
