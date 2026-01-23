/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_activity.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 00:28:38 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/21 23:18:38 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to print out the msg in context.
	We use meal->lock no to block the resource from other philos but to block it
	from the monitor (main thread). The other philos wont read/write in
	someone's elses last_meal_time because they are link to each individual
	philo and that makes it safe since there's no conflict between philos.
	However, the monitor CAN and WILL (probably...) read at the same time the
	philo is writing last_meal_time so in order to make sense out of it, we
	need to block the monitor from reading till the writing part is over.

	The print_lock mutex is to prevent multiple philos from printing at the
	same time, having an scrambled output as a result.
*/

static void	update_last_meal_time(t_dinning_info *data, t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_time = philo_time(data);
	pthread_mutex_unlock(&philo->meal_lock);
}

void	print_msg(t_dinning_info *data, t_philo *philo, int msg)
{
	if (msg == FORK)
	{
		pthread_mutex_lock(&data->print_lock);
		printf("%llu %d has taken a fork\n", philo_time(data), philo->id);
		pthread_mutex_unlock(&data->print_lock);
	}
	if (msg == EAT)
	{
		update_last_meal_time(data, philo);
		pthread_mutex_lock(&data->print_lock);
		printf("%llu %d is eating\n", philo->last_meal_time, philo->id);
		pthread_mutex_unlock(&data->print_lock);
	}
	else if (msg == SLEEP)
	{
		pthread_mutex_lock(&data->print_lock);
		printf("%llu %d is sleeping\n", philo_time(data), philo->id);
		pthread_mutex_unlock(&data->print_lock);
	}
	else if (msg == THINK)
	{
		pthread_mutex_lock(&data->print_lock);
		printf("%llu %d is thinking\n", philo_time(data), philo->id);
		pthread_mutex_unlock(&data->print_lock);
	}
}

/*
	Function to check if we should print the activity or not depending on
	wether the philo is dead or not
*/

void	check_if_print_msg(t_dinning_info *data, t_philo *philo, int msg)
{
	if (is_it_dead(data))
		return ;
	print_msg(data, philo, msg);
}