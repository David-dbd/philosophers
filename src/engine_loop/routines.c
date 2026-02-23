/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:50:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/02/23 17:28:37 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static int check_fix(t_dinning_info *data, t_philo *philo)
{
	int flag;

	flag = FALSE;
	pthread_mutex_lock(philo->start_lock);
	if (data->start)
		flag = TRUE;
	pthread_mutex_unlock(philo->start_lock);
	return (flag);
}

static void	wait_for_start(t_dinning_info *data, t_philo *philo)
{
	usleep(8000);
	while (!check_fix(data, philo))
		usleep(100);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_time = philo_time(data);
	pthread_mutex_unlock(&philo->meal_lock);
	if (philo->id % 2 != 0)
		usleep(2000);
}

void	*finite_routine(void *arg)
{
	t_philo			*philo;
	t_dinning_info	*data;
	int				i;

	i = 0;
	philo = (t_philo *)arg;
	data = philo->data;
	wait_for_start(data, philo);
	while (i < data->n_meals)
	{
		philos_eat(data, philo);
		if (is_it_dead(data))
			break ;
		philos_sleep(data, philo);
		if (is_it_dead(data))
			break ;
		i++;
	}
	return (NULL);
}

void	*infinite_routine(void *arg)
{
	t_philo			*philo;
	t_dinning_info	*data;

	philo = (t_philo *)arg;
	data = philo->data;
	wait_for_start(data, philo);
	while (1)
	{
		philos_eat(data, philo);
		if (is_it_dead(data))
			break ;
		philos_sleep(data, philo);
		if (is_it_dead(data))
			break ;
	}
	return (NULL);
}
