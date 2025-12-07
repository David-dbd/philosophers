/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 16:36:49 by davdiaz-          #+#    #+#             */
/*   Updated: 2025/12/07 22:26:19 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

/* ************************************************************************** */
/*                              LIBRARIES                                     */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <stdbool.h>

/* ************************************************************************** */
/*                              MACROS                                        */
/* ************************************************************************** */

//VALUES
# define MAX_PHILOS							200
# define MIN_PHILOS							1

//RETURNS
# define ERROR								-1
# define SUCCESS							1

//BOOL
# define TRUE								1
# define FALSE								0
# define DEAD								1
# define LOCKED								1
# define UNLOCKED							0
# define ACTIVE								1
# define NOT_ACTIVE							0

//MESSAGE LOG
# define FORK_LOG	"%d %s has taken a fork\n"
# define EAT_LOG	"%d %s is eating\n"
# define SLEEP_LOG	"%d %s is sleeping\n"
# define THINK_LOG	"%d %s is thinking\n"
# define DEAD_LOG	"%d %s died\n"

/* ************************************************************************** */
/*                              STRUCS                                        */
/* ************************************************************************** */

typedef struct s_philosopher
{
	int					id;
	u_int64_t			last_meal_time;
	pthread_mutex_t		*left_side_fork;
	pthread_mutex_t		*right_side_fork;
	pthread_t			*thread;
}	t_philo;

typedef struct s_dinning_info
{
	t_philo			*philos;
	int				n_philos;
	int				n_meals;
	bool			meals_arg;
	bool			philo_is_dead;
	u_int64_t		time_to_eat;
	u_int64_t		time_to_sleep;
	u_int64_t		time_to_die;
	pthread_mutex_t	*forks;
	pthread_t		*threads;
}	t_dinning_info;

/* ************************************************************************** */
/*                              FUNCTIONS                                     */
/* ************************************************************************** */

void	clean_program(t_dinning_info *data);
int		finite_routine(t_dinning_info *data);
int		infinite_routine(t_dinning_info *data);
int		choose_routine_type(t_dinning_info *data);
int		philos_eat(t_dinning_info *data, t_philo *philo);
int		check_death(t_dinning_info *data, t_philo *philo);
int		philos_sleep(t_dinning_info *data, t_philo *philo);
int		init_data(t_dinning_info *data, int argc, char **argv);

//libft
int		ft_isdigit(int c);
int		is_not_numerical(const char *str);
void	*ft_calloc(size_t num, size_t size);

#endif