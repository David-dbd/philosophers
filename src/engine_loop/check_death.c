/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_death.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 21:33:02 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/07 22:21:58 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to check if a philo died. If so, we print the message and return
*/

int	check_death(t_dinning_info *data, t_philo *philo)
{
	u_int64_t	now;

	now = get_time_ms();
	if (now - philo->last_meal_time > data->time_to_die)
	{
		printf("%llu %d died\n", now, philo->id);
		return (TRUE);
	}
	return (FALSE);
}