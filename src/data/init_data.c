/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 19:18:44 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/08 18:40:53 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Function to create the arr of philos. Check that the amount is valid
	and assigns the id's of each one
*/

static int	create_philos(t_dinning_info *data)
{
	int	i;

	i = 0;
	if (data->n_philos < MIN_PHILOS || data->n_philos > MAX_PHILOS)
		return (ERROR);
	data->philos = ft_calloc(data->n_philos, sizeof(t_philo));
	if (!data->philos)
		return (ERROR);
	while (i < data->n_philos)
	{
		data->philos[i].id = i;
		data->philos[i].last_meal_time = 0;
		data->philos[i].data = data;
		i++;
	}
	data->philo_is_dead = FALSE;
	data->start = FALSE;
	data->start_time = 0;
	return (0);
}

/*
	Function to create the forks. We also intialize
	them all with pthread_mutex_init
*/

static int	create_forks_and_print(t_dinning_info *data)
{
	int	i;

	i = 0;
	data->forks = ft_calloc(data->n_philos, sizeof(pthread_mutex_t));
	if (!data->forks)
	{
		clean_program(data);
		return (ERROR);
	}
	while (i < data->n_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
		{
			clean_program(data);
			return (ERROR);
		}
		i++;
	}
	if (pthread_mutex_init(&data->print_death, NULL)
			|| pthread_mutex_init(&data->print_activity, NULL)) //mutex para el print
	{
		clean_program(data);
		return (ERROR);
	}
	return (0);
}

static int	create_threads(t_dinning_info *data)
{
	int	i;

	i = 0;
	data->threads = ft_calloc(data->n_philos, sizeof(pthread_t));
	if (!data->threads)
	{
		clean_program(data);
		return (ERROR);
	}
	while (i < data->n_philos)
	{
		data->philos[i].thread = &data->threads[i];
		i++;
	}
	return (0);
}

/*
	Function to check if the times and meals given are valid.
	If not we clean the memeory
*/

static int	check_times_and_meals(t_dinning_info *data)
{
	if (data->time_to_die < 100 || data->time_to_eat < 100
			|| data->time_to_sleep < 100
			|| (data->n_meals <= 0 && data->meals_arg == ACTIVE))
	{
		clean_program(data);
		return (ERROR);
	}
	return (0);
}

static void	hand_out_forks(t_philo *philos, pthread_mutex_t *forks, int n_philo)
{
	int	i;

	i = 0;
	while (i < n_philo)
	{
		philos[i].left_side_fork = &forks[i];
		philos[i].right_side_fork = &forks[(i + 1) % n_philo]; //para que el ultimo fork vuelva a 0, es decir, circular
		i++;
	}
}

/*
	Function to intialize all the data
*/

int	init_data(t_dinning_info *data, int argc, char **argv)
{
	data->n_philos = ft_atoi(argv[1]); 
	//printf("n_philos: %d\n", data->n_philos);
	if (create_philos(data) == ERROR)
		return (ERROR);
	if (create_forks_and_print(data) == ERROR)
		return (ERROR);
	if (create_threads(data) == ERROR)
		return (ERROR);
	data->time_to_die = (u_int64_t)ft_atoi(argv[2]);//cambiar atoi por strtoul
	//printf("time_to_dia: %llu\n", data->time_to_die);
	data->time_to_eat = (u_int64_t)ft_atoi(argv[3]);//cambiar atoi por strtoul
	//printf("time_to_eat: %llu\n", data->time_to_eat);
	data->time_to_sleep = (u_int64_t)ft_atoi(argv[4]);//cambiar atoi por strtoul
	//printf("time_to_sleep: %llu\n", data->time_to_sleep);
	if (argc == 6)
	{
		data->n_meals = ft_atoi(argv[5]);
		data->meals_arg = ACTIVE;
	}
	else
	{
		data->n_meals = 0;
		data->meals_arg = NOT_ACTIVE;
	}
	if (check_times_and_meals(data) == ERROR)
		return (ERROR);
	hand_out_forks(data->philos, data->forks, data->n_philos);
	return (SUCCESS);
}
