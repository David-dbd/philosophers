/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_dead.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:40:20 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/02/18 17:27:12 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Functions to set the dead and verify the state. Why is it a function
	if it's just three lines?
	I dont want to have to use these three lines every time I do a checking
	or just setting it up, so with this I just have to call the 
	function and that's it.
*/

void	set_dead(t_dinning_info *data)
{
	pthread_mutex_lock(&data->dead_lock);
	data->philo_is_dead = TRUE;
	pthread_mutex_unlock(&data->dead_lock);
}

int	is_it_dead(t_dinning_info *data)
{
	int	is_dead;

	pthread_mutex_lock(&data->dead_lock);
	is_dead = data->philo_is_dead;
	pthread_mutex_unlock(&data->dead_lock);
	return (is_dead);
}
