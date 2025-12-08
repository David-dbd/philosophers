/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:50:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/08 19:01:19 by davdiaz-         ###   ########.fr       */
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
		while (!data->start)
			usleep(1000); // espera hasta que el main libere el inicio
		if (philos_eat(data, philo) == DEAD)
			break;
		if (data->philo_is_dead == TRUE)
            break ;
		if (philos_sleep(data, philo) == DEAD)
			break ;
		if (data->philo_is_dead == TRUE)
            break ;
		//if (check_philos_status(data) == DEAD)
		//	break ;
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
		while (!data->start)
			usleep(1000); // espera hasta que el main libere el inicio
		philos_eat(data, philo);
		if (data->philo_is_dead == TRUE)
            break ;
		philos_sleep(data, philo);
		if (data->philo_is_dead == TRUE)
            break ;
		//if (check_philos_status(data) == DEAD)
		//	break ;
	}
	return (NULL);
}