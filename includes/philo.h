/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 16:36:49 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/26 19:14:38 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

/* ************************************************************************** */
/*                              LIBRARIES                                     */
/* ************************************************************************** */

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <string.h>
# include <stdbool.h>
# include <sys/time.h>
# include <limits.h>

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
# define DEAD								5
# define FORK								0
# define EAT								1
# define SLEEP								2
# define THINK								3
# define FULL								4
# define ACTIVE								1
# define NOT_ACTIVE							0

/* ************************************************************************** */
/*                              STRUCS                                        */
/* ************************************************************************** */

typedef struct s_dinning_info t_dinning_info;

typedef struct s_philosopher
{
	int					id;
	int					meals_eaten_count;
	bool				ready_to_eat;
	u_int64_t			last_meal_time;
	pthread_mutex_t		*left_side_fork;
	pthread_mutex_t		*right_side_fork;
	pthread_mutex_t		meal_lock;
	pthread_t			*thread;
	t_dinning_info		*data;
}	t_philo;

struct s_dinning_info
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
	pthread_mutex_t	print_lock;
	pthread_mutex_t	dead_lock;
	pthread_t		*threads;
	bool			start;
	u_int64_t		start_time;
};

/* ************************************************************************** */
/*                              FUNCTIONS                                     */
/* ************************************************************************** */

//data
int		init_data(t_dinning_info *data, int argc, char **argv);
int		check_times_and_meals(t_dinning_info *data);
void	check_meals_arg(int argc, char **argv, t_dinning_info *data);

//routines
u_int64_t	philo_time(t_dinning_info *data);
void		*finite_routine(void *arg);
void		*infinite_routine(void *arg);
void		clean_program(t_dinning_info *dat, int last_mutex_to_failed, int g);
int			choose_routine_type(t_dinning_info *data);
void		philos_eat(t_dinning_info *data, t_philo *philo);
void		philos_sleep(t_dinning_info *data, t_philo *philo);
void		check_philo_death(t_dinning_info *data, t_philo *philo);
int			are_they_full(t_dinning_info *data);
void		print_msg(t_dinning_info *data, t_philo *philo, int msg);
void	check_if_print_msg(t_dinning_info *data, t_philo *philo, int msg);
void		set_dead(t_dinning_info *data);
int			is_it_dead(t_dinning_info *data);
void		one_philo(t_dinning_info *data, t_philo *philo);
u_int64_t	get_current_time_ms(void);

//libft
int				ft_isdigit(int c);
int				is_not_numerical(const char *str);
void			*ft_calloc(size_t num, size_t size);
unsigned long	ft_strtoi(const char *str);
#endif