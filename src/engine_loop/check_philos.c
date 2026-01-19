/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_philos.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 21:33:02 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/19 04:32:32 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to check if a philo died. If so, we print the message
*/

void	check_philo_death(t_dinning_info *data, t_philo *philo)
{
	u_int64_t	now;

	now = philo_time(data);
	pthread_mutex_lock(&philo->meal_lock);
	if (now - philo->last_meal_time > data->time_to_die)
	{
		pthread_mutex_lock(&data->print_death);
		printf("%llu %d died\n", now, philo->id);
		pthread_mutex_unlock(&data->print_death);
		data->philo_is_dead = TRUE;
	}
	pthread_mutex_unlock(&philo->meal_lock);
}