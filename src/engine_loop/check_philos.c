/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_philos.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 21:33:02 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/11 03:39:53 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to check if a philo died. If so, we print the message
*/

void	check_philo_death(t_dinning_info *data, t_philo *philo)
{
	pthread_mutex_lock(&data->print_death);
	u_int64_t	now;

	now = philo_time(data);
	if (now - philo->last_meal_time > data->time_to_die)
	{
		printf("%llu %d died\n", now, philo->id);
		data->philo_is_dead = TRUE;
	}
	pthread_mutex_unlock(&data->print_death);
}

/*
	Fucntion to check if the status is dead SOBRAAAA!!!!
*/

int	check_philos_status(t_dinning_info *data)
{
	if (data->philo_is_dead)
		return (DEAD);
	return (SUCCESS);
}