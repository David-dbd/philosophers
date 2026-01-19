/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 16:04:42 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/19 01:39:34 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

/*
	Checks that there's the right number of args and checks that every argv is
	numerical and does not contain anything else
*/

static int	validate_args(int argc, char **argv)
{
	int	i;

	i = 0;
	if (argc < 5 || argc > 6)
		return (ERROR);
	while (i < argc - 1)
	{
		if (is_not_numerical(argv[i + 1])) //si contienen letras
		{
			//printf("Error \n");
			return (ERROR);
		}
		i++;
	}
	return (0);
}

/*
	Flow of the program:
	* Check for invalid args;
	* Inits memory and data;
	* Goes into loop;
*/

int	main(int argc, char **argv)
{
	t_dinning_info	data;

	if (validate_args(argc, argv) == ERROR)
		return (1);
	//printf("1\n");
	if (init_data(&data, argc, argv) == ERROR) //poner un clean dentro de cada funcion cuando haya un error
		return (1);
	//printf("2\n");
	if (choose_routine_type(&data) == ERROR)
		return (1);
	//printf("3\n");
	return (0);
}