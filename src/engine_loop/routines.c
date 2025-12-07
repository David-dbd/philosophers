/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:50:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/07 22:21:13 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

int	finite_routine(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_meals)
	{
		if (philos_eat(data, &data->philos[data->philos->id]) == ERROR)
			break ;
		if (philos_sleep(data, &data->philos[data->philos->id]) == ERROR)
			break ;
		i++;
	}
	clean_program(data);
	if (i < data->n_meals)
		return (ERROR);
	return (SUCCESS);
}

int	infinite_routine(t_dinning_info *data)
{
	while (1)
	{
		if (philos_eat(data, &data->philos[data->philos->id]) == ERROR)
			break ;
		if (philos_sleep(data, &data->philos[data->philos->id]) == ERROR)
			break ;
	}
	clean_program(data);
	return (SUCCESS);
}