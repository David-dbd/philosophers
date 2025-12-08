/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_program.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 19:37:48 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/08 10:01:57 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to clean the memory of the program as well to set all values back
	to NULL/0
*/

static void	clean_forks(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_philos)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	free (data->forks);
	if (&data->print_death)
		pthread_mutex_destroy(&data->print_death);
}

void	clean_program(t_dinning_info *data)
{
	int	i;

	i = 0;
	if (data->forks)
		clean_forks(data);
	if (data->philos)
		free (data->philos);
	if (data->threads)
		free (data->threads);
	*data = (t_dinning_info){0};
}