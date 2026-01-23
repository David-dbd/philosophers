/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_program.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 19:37:48 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/20 21:43:26 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to clean the memory of the program as well to set all values back
	to NULL/0
*/

static void	clean_forks(t_dinning_info *data, int last_mutex_to_fail)
{
	int	i;

	i = 0;
	while (i < last_mutex_to_fail) //do i need to know what's the last mutex to fail?
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philos[i].meal_lock);
		i++;
	}
	free (data->forks);
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->dead_lock);
}

void	clean_program(t_dinning_info *data, int last_mutex_to_failed)
{
	if (data->forks)
		clean_forks(data, last_mutex_to_failed);
	if (data->philos)
		free (data->philos);
	if (data->threads)
		free (data->threads);
	*data = (t_dinning_info){0};
}