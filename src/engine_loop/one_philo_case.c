/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   one_philo_case.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 18:01:37 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/02/18 17:26:59 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

void	one_philo(t_dinning_info *data, t_philo *philo)
{
	pthread_mutex_lock(philo->left_side_fork);
	print_msg(data, philo, FORK);
	while (1)
	{
		check_philo_death(data, philo);
		if (data->philo_is_dead)
			break ;
	}
	pthread_mutex_unlock(philo->left_side_fork);
}
