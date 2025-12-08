/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_time.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 09:52:22 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/08 18:37:04 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

u_int64_t	get_current_time_ms(void) // Función auxiliar para obtener el epoch time
{
	struct timeval		tv;

	if (gettimeofday(&tv, NULL))
		return (ERROR); // O manejar el error
	return ((tv.tv_sec * (u_int64_t)1000) + (tv.tv_usec / 1000));
}

// philo_time ahora devuelve el tiempo transcurrido
u_int64_t	philo_time(t_dinning_info *data)
{
    // ¡Devuelve el tiempo transcurrido desde el inicio!
	return (get_current_time_ms() - data->start_time);
}