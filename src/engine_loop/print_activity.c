/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_activity.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 00:28:38 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/13 19:47:24 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

void	print_msg(t_dinning_info *data, t_philo *philo, int msg)
{
	if (msg == FORK)
	{
		pthread_mutex_lock(&data->print_activity);
		printf("%llu %d has taken a fork\n", philo_time(data), philo->id);
		pthread_mutex_unlock(&data->print_activity);
	}
	if (msg == EAT)
	{
		pthread_mutex_lock(&data->print_activity);
		philo->last_meal_time = philo_time(data);
		//printf("%llu my new time\n", philo->last_meal_time);
		printf("%llu %d is eating\n", philo->last_meal_time, philo->id);
		pthread_mutex_unlock(&data->print_activity);
	}
	else if (msg == SLEEP)
	{
		pthread_mutex_lock(&data->print_activity);
		printf("%llu %d is sleeping\n", philo_time(data), philo->id);
		pthread_mutex_unlock(&data->print_activity);
	}
	else if (msg == THINK)
	{
		pthread_mutex_lock(&data->print_activity);
		printf("%llu %d is thinking\n", philo_time(data), philo->id);
		pthread_mutex_unlock(&data->print_activity);
	}
}
