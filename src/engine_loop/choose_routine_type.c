/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   choose_routine_type.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 19:27:17 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/17 20:15:25 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static int	finite(t_dinning_info *data)
{
	int	i;

	i = 0;
	//printf("%d\n", data->n_philos);
	while (i < data->n_philos)
	{
		if (pthread_create(&data->threads[i], NULL, finite_routine,
			&data->philos[i]))
		{
			clean_program(data, data->n_philos);
			return (ERROR);
		}
		//printf("1.1.1\n");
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
			clean_program(data, data->n_philos);
			return (ERROR);
		}
		i++;
	}
	return (SUCCESS);
}

static int	wait_threads(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_philos)
	{
		if (pthread_join(data->threads[i], NULL))
		{
			clean_program(data, data->n_philos);
			return (ERROR);
		}
		i++;
	}
	return (SUCCESS);
}

static int	check_all_philos_death(t_dinning_info *data)
{
	int	i;

	i = 0;
	while (i < data->n_philos)
	{
		if (data->philo_is_dead == TRUE)
			return (DEAD);
		check_philo_death(data, &data->philos[i]);
		//printf("It gets here \n");
		i++;
	}
	return (SUCCESS);
}

/*
	Se verifica si la rutina es infinita o si es finita. En cada caso se
	usa pthread_create(); para asignar los threads creados en init_data a la
	rutina deseada.
*/

int	choose_routine_type(t_dinning_info *data)
{
	if (data->meals_arg == ACTIVE)
	{
		//printf("1.1\n");
		if (finite(data) == ERROR)
			return (ERROR);
	}
	else if (data->meals_arg == NOT_ACTIVE)
	{	
		//printf("1.2\n");
		if (infinite(data) == ERROR)
			return (ERROR);
	}
	//usleep(1000); //just in case. I´m giving some more time to The threads to set up.
	//update_last_meal_time(data);
	data->start_time = get_current_time_ms();
	for (int i = 0; i < data->n_philos; i++)
		data->philos[i].last_meal_time = philo_time(data);
	data->start = TRUE;
	while (data->philo_is_dead == FALSE)
	{
		usleep(1000);
		if (check_all_philos_death(data) == DEAD) //might be redundant since check_all_philos_death already sets the philo_is_dead = TRUE
			break ;
		//usleep(100); // Pausa para evitar que el CPU se sature
	}
	if (wait_threads(data) == ERROR)//bloquea el hilo principal para que espere a que los threads terminen su tarea
		return (ERROR);
	return (SUCCESS);
}
