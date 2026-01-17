/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:50:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/17 20:12:55 by davdiaz-         ###   ########.fr       */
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
	philo->last_meal_time = philo_time(data);
	while (i < data->n_meals)
	{
		while (!data->start)
			usleep(100); // espera hasta que el main libere el inicio
		if (!philo->ready_to_eat)
		{
			print_msg(data, philo, FORK);
			philo->ready_to_eat = TRUE;
		}
		philos_eat(data, philo);
		if (data->philo_is_dead == TRUE)
			break ;
		philos_sleep(data, philo);
		if (data->philo_is_dead == TRUE)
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
		while (!data->start)
			usleep(1000); // espera hasta que el main libere el inicio
		philos_eat(data, philo);
		if (data->philo_is_dead == TRUE)
			break ;
		philos_sleep(data, philo);
		if (data->philo_is_dead == TRUE)
			break ;
	}
	return (NULL);
}