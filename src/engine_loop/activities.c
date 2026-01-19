/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   activities.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:59:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/19 04:50:01 by davdiaz-         ###   ########.fr       */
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

static void	one_philo(t_dinning_info *data, t_philo *philo)
{
	pthread_mutex_lock(philo->left_side_fork);
	print_msg(data, philo, FORK);
	while (1)
	{
		check_philo_death(data, philo);
		if (data->philo_is_dead)
			break ;
	}
	pthread_mutex_unlock(philo->left_side_fork);
}

static void	sleep_philo(t_philo *philo, int activity)
{
	u_int64_t	limit;

	limit = 0;
	if (activity == EAT)
		limit = philo_time(philo->data) + philo->data->time_to_eat;
	else if (activity == SLEEP)
		limit = philo_time(philo->data) + philo->data->time_to_sleep;
	while (philo_time(philo->data) < limit)
	{
		check_philo_death(philo->data, philo);
		if (philo->data->philo_is_dead)
			break ;
		usleep(100);
	}
}

/*
	Function to emulate the eating time of the philos. Here we apply the general
	rule: 
	"Every philo has to first pick up the fork with smaller value/id
	and then pick up the greater one"
	This will create an almost perfect cicle where we almost hit a deadlock,
	except that the first philo will choose the fork[0] instead 
	of the fork[n - 1] which is the greatest value. Therefore he'll break the
	symetry, allowing the program to have flow.

	We use "first" and "second" since we dont really know which one is what.
	Eg. data->fork[?] = min(); data->fork[?] = max();
*/

void	philos_eat(t_dinning_info *data, t_philo *philo)
{
	int				left_id;
	int				right_id;
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (data->n_philos == 1)
		return (one_philo(data, philo));
	if (data->philo_is_dead == TRUE)
		return ;
	left_id = philo->id;
	right_id = (philo->id + 1) % data->n_philos;
	first = min(data, left_id, right_id);
	second = max(data, left_id, right_id);
	pthread_mutex_lock(first);
	print_msg(data, philo, FORK);
	if (data->philo_is_dead == TRUE)
		return ;
	pthread_mutex_lock(second);
	print_msg(data, philo, FORK);
	print_msg(data, philo, EAT);
	sleep_philo(philo, EAT);
	//usleep(data->time_to_eat * 1000);
	pthread_mutex_unlock(second);
	pthread_mutex_unlock(first);
}

void	philos_sleep(t_dinning_info *data, t_philo *philo)
{
	print_msg(data, philo, SLEEP);
	//usleep(data->time_to_sleep * 1000);
	sleep_philo(philo, SLEEP);
	print_msg(data, philo, THINK);
}
