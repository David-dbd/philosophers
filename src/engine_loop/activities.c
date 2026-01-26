/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   activities.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:59:39 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/26 19:33:08 by davdiaz-         ###   ########.fr       */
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
	Function to simulate the time interval the philo has to eat/sleep.
	We do it by slices instead of the whole thing. This way we can constaly
	check if someone died and detect it fast! We have a little check before
	the simulation so that we dont waste time with it when there's no case
	to do it in the first place because someone is dead
*/

static void	activity_time(t_philo *philo, int activity)
{
	u_int64_t	limit;

	limit = 0;
	if (is_it_dead(philo->data))
		return ;
	if (activity == EAT)
		limit = philo_time(philo->data) + philo->data->time_to_eat;
	else if (activity == SLEEP)
		limit = philo_time(philo->data) + philo->data->time_to_sleep;
	while (philo_time(philo->data) < limit)
	{
		if (is_it_dead(philo->data))
			break ;
		usleep(500);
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
	left_id = philo->id;
	right_id = (philo->id + 1) % data->n_philos;
	first = min(data, left_id, right_id);
	second = max(data, left_id, right_id);
	pthread_mutex_lock(first);
	check_if_print_msg(data, philo, FORK);
	pthread_mutex_lock(second);
	check_if_print_msg(data, philo, FORK);
	check_if_print_msg(data, philo, EAT);
	activity_time(philo, EAT);
	if (!is_it_dead(data))
	{
		pthread_mutex_lock(&philo->meal_lock);
		philo->meals_eaten_count++;
		pthread_mutex_unlock(&philo->meal_lock);
	}
	pthread_mutex_unlock(second);
	pthread_mutex_unlock(first);
}

void	philos_sleep(t_dinning_info *data, t_philo *philo)
{
	check_if_print_msg(data, philo, SLEEP);
	activity_time(philo, SLEEP);
	check_if_print_msg(data, philo, THINK);
	if (data->n_philos % 2 != 0)
	{
		// Si el tiempo de comer es mayor o igual al de dormir, el sistema se satura.
		// Hacemos que el filósofo espere un poquito antes de volver a intentar comer.
		if (data->time_to_eat >= data->time_to_sleep)
		usleep(1000); // 1ms de cortesía para no acaparar los tenedores
	}
}
