/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_program.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 19:37:48 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/02/20 15:16:47 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to clean the memory of the program as well to set all values back
	to NULL/0
*/

static void	clean_global_mutex(t_dinning_info *data, int global)
{
	pthread_mutex_destroy(&data->print_lock);
	if (global == 2)
		pthread_mutex_destroy(&data->dead_lock);
}

static void	clean_forks(t_dinning_info *data, int last_mutex_to_fail)
{
	int		i;

	i = 0;
	while (i < last_mutex_to_fail)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	free(data->forks);
}

static void	clean_meal_lock(t_dinning_info *data, int last_mutex_to_fail)
{
	int	i;

	i = 0;
	while (i < last_mutex_to_fail)
	{
		pthread_mutex_destroy(&data->philos[i].meal_lock);
		i++;
	}
}

void	clean_program(t_dinning_info *data, int last_m, int last_f, int glo)
{
	clean_meal_lock(data, last_m);
	if (data->forks)
		clean_forks(data, last_f);
	if (glo)
		clean_global_mutex(data, glo);
	if (data->philos)
		free (data->philos);
	if (data->threads)
		free (data->threads);
	*data = (t_dinning_info){0};
}
