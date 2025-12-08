/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:50:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/08 10:01:11 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

void	*finite_routine(void *arg)
{
	t_philo	*philo;
	t_dinning_info	*data;
	int	i;

	i = 0;
	philo = (t_philo *)arg;
	data = philo->data;
	while (i < data->n_meals)
	{
		if (philos_eat(data, philo) == DEAD)
			break ;
		if (philos_sleep(data, philo) == DEAD)
			break ;
		i++;
	}
	return (NULL);
}

void	*infinite_routine(void *arg)
{
	t_philo	*philo;
	t_dinning_info	*data;

	philo = (t_philo *)arg;
	data = philo->data;
	while (1)
	{
		if (philos_eat(data, philo) == DEAD)
			break ;
		if (philos_sleep(data, philo) == DEAD)
			break ;
	}
	return (NULL);
}