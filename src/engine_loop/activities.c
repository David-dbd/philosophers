/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   activities.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:59:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/07 22:22:16 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static pthread_mutex_t	*min(t_dinning_info *data, int left_id, int right_id)
{
	if (left_id < right_id)
		return (&data->forks[left_id]);
	return (&data->forks[right_id]);
}

static pthread_mutex_t	*max(t_dinning_info *data, int left_id, int right_id)
{
	if (left_id > right_id)
		return (&data->forks[left_id]);
	return (&data->forks[right_id]);
}

/*
	Function to emuate the eating time of the philos. Here we apply the general
	rule: 
	"Every philo has to first pick up the fork with smaller value/id
	and then pick up the greater one"
	This will create an almost perfect cicle where we almost hit a deadlock,
	except that the first philo will choose the fork[0] instead 
	of the fork[n - 1] which is the greatest value. Therefore he'll break the
	symetry, allowing the program to have flow
*/

int	philos_eat(t_dinning_info *data, t_philo *philo)
{
	int				left_id;
	int				right_id;
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	left_id = philo->id;
	right_id = (philo->id + 1) % data->n_philos;
	first = min(data, left_id, right_id);
	second = max(data, left_id, right_id);
	pthread_mutex_lock(first);
	pthread_mutex_lock(second);
	philo->last_meal_time = get_time_ms();
	printf("%llu %d is eating\n", philo->last_meal_time, philo->id);
	usleep(data->time_to_eat * 1000);
	pthread_mutex_unlock(second);
	pthread_mutex_unlock(first);
	if (check_death(data, philo))
	{
		clean_program(data);
		return (ERROR);
	}
	return (SUCCESS);
}

int	philos_sleep(t_dinning_info *data, t_philo *philo)
{
	printf("%llu %d is sleeping\n", get_time_ms(), philo->id);
	usleep(data->time_to_sleep * 1000);
	if (check_death(data, philo))
	{
		clean_program(data);
		return (ERROR);
	}
	return (SUCCESS);
}

