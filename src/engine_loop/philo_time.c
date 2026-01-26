/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_time.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 09:52:22 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/26 19:47:32 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

u_int64_t	get_current_time_ms(void)
{
	struct timeval		tv;

	if (gettimeofday(&tv, NULL))
		return (ERROR);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

u_int64_t	philo_time(t_dinning_info *data)
{
	return (get_current_time_ms() - data->start_time);
}