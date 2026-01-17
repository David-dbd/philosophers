/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_last_meal_time.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 19:48:29 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/13 19:59:36 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

void	update_last_meal_time(t_dinning_info *data)
{
	int	i;
	int	time;

	i = 0;
	time = get_current_time_ms();
	while (i < data->n_philos)
	{
		data->philos[i].last_meal_time = time; //so they can all start at the same time instead of doing last_time_meal = get=current_time_ms();
		i++;
	}
}