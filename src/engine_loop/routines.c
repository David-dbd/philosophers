/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:50:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/07 19:18:44 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

int	finite_routine(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_meals)
	{
		philos_eat(data, &data->philos[data->philos->id]);
		philos_sleep();
		philos_think();
		i++;
	}
	return (SUCCESS);
}

int	infinite_routine(t_dinning_info *data)
{
	while (1)
	{
		philos_eat(data, &data->philos[data->philos->id]);
		philos_sleep(data);
		philos_think(data);
	}
}