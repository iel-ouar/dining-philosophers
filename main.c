/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 15:30:56 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/07/23 18:01:07 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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
	clean_work(&data);
}
