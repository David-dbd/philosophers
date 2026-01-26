/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   choose_routine_type.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 19:27:17 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/26 19:17:22 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static int	finite(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_philos)
	{
		if (pthread_create(&data->threads[i], NULL, finite_routine,
			&data->philos[i]))
		{
			clean_program(data, data->n_philos, 2);
			return (ERROR);
		}
		i++;
	}
	return (SUCCESS);
}

static int	infinite(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_philos)
	{
		if (pthread_create(&data->threads[i], NULL, infinite_routine,
			&data->philos[i]))
		{
			clean_program(data, data->n_philos, 2);
			return (ERROR);
		}
		i++;
	}
	return (SUCCESS);
}

static int	wait_threads(t_dinning_info *data)
{
	int	i;
	int	system_error;

	i = 0;
	system_error = SUCCESS;
	while (i < data->n_philos)
	{
		if (pthread_join(data->threads[i], NULL))
			system_error = ERROR;
		i++;
	}
	if (system_error == ERROR)
	{
		clean_program(data, data->n_philos, 2);
		return (ERROR);
	}
	return (SUCCESS);
}

static int	check_all_philos_state(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_philos)
	{
		if (data->meals_arg == ACTIVE)
		{
			if (are_they_full(data))
				return (FULL);
		}
		if (is_it_dead(data))
			return (DEAD);
		check_philo_death(data, &data->philos[i]);
		i++;
	}
	return (SUCCESS);
}

/*
	Se verifica si la rutina es infinita o si es finita. En cada caso se
	usa pthread_create(); para asignar los threads creados en init_data a la
	rutina deseada.
	get_current_time_ms(); goes first so that when the threads are create it and
	they try to set last_meal_time they can get a relative time to start_time
	and not the aboslute time of the system's clock
*/

int	choose_routine_type(t_dinning_info *data)
{
	int	philo_state;

	philo_state = 0;
	if (data->meals_arg == ACTIVE)
	{
		if (finite(data) == ERROR)
			return (ERROR);
	}
	else if (data->meals_arg == NOT_ACTIVE)
	{	
		if (infinite(data) == ERROR)
			return (ERROR);
	}
	data->start_time = get_current_time_ms();
	data->start = TRUE;
	while (is_it_dead(data) == FALSE)
	{
		philo_state = check_all_philos_state(data);
		if (philo_state == DEAD || philo_state == FULL) //might be redundant since check_all_philos_death already sets the philo_is_dead = TRUE
			break ;
		usleep(100); // Pausa para evitar que el CPU se sature porque sino este loop monopoliza el procesador
	}
	if (wait_threads(data) == ERROR)//bloquea el hilo principal para que espere a que los threads terminen su tarea
		return (ERROR);
	return (SUCCESS);
}
