/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_philos.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 21:33:02 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/26 18:25:37 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to check if a philo died. If so, we print the message.
	The print_death mutex is to block the ohilos from printing.
	The meal_lock is to prevent the actual philo from writing the last_meal_t
	The reason one is individual and the other is global is because when we
	want to print somenthing we need to use the global mutex (print_death) to
	block all the threads, while on the other hand, we only use the indivual
	mutex to block either an specific thread or the monitor. Think of it as:
	The print is used by everyone and theres only one so we need to share it.
	The last_meal_time is not share and every philo has its own.
*/

void	check_philo_death(t_dinning_info *data, t_philo *philo)
{
	u_int64_t	now;
	//u_int64_t time_since_meal;
	
	if (is_it_dead(data))
		return ;
	pthread_mutex_lock(&philo->meal_lock);
	now = philo_time(data);
	//time_since_meal = now - philo->last_meal_time;
	if (data->meals_arg == ACTIVE && philo->meals_eaten_count == data->n_meals)
	{
		pthread_mutex_unlock(&philo->meal_lock);
		return ;
	}
	if (now - philo->last_meal_time > data->time_to_die)
	{
		pthread_mutex_lock(&data->print_lock);
		printf("%llu %d died\n", now, philo->id);
		pthread_mutex_unlock(&data->print_lock);
		set_dead(data);
		#ifdef DEBUG_MODE
		printf("DEBUG KILL: Time:%llu | LastMeal:%llu | Diff:%llu | Limit:%llu\n", 
			now, philo->last_meal_time, time_since_meal, data->time_to_die);
		#endif
	}
	pthread_mutex_unlock(&philo->meal_lock);
}

int	are_they_full(t_dinning_info *data)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < data->n_philos)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		if (data->philos[i].meals_eaten_count == data->n_meals)
			count++;
		pthread_mutex_unlock(&data->philos[i].meal_lock);
		i++;
	}
	if (count == data->n_philos)
		return (TRUE);
	return (FALSE);
}