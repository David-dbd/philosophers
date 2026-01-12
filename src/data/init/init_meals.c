/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_meals.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 19:16:29 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/11 23:42:33 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/philo.h"

/*
	Function to check if the user input a 6th argument indicating the number
	of meals. If true, then we activate the flag. If false, we deactivate the 
	flag.
*/

void	check_meals_arg(int argc, char **argv, t_dinning_info *data)
{
	if (argc == 6)
	{
		data->n_meals = (int)ft_strtoi(argv[5]);
		data->meals_arg = ACTIVE;
	}
	else
	{
		data->n_meals = 0;
		data->meals_arg = NOT_ACTIVE;
	}
}

/*
	Function to check if the times and meals given are valid.
	If not we clean the memeory
*/

int	check_times_and_meals(t_dinning_info *data)
{
	if (data->time_to_die < 100 || data->time_to_eat < 100
			|| data->time_to_sleep < 100
			|| (data->n_meals <= 0 && data->meals_arg == ACTIVE))
	{
		//printf("Error max \n");
		clean_program(data, data->n_philos);
		return (ERROR);
	}
	return (0);
}