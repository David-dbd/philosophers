/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 17:15:13 by davdiaz-          #+#    #+#             */
/*   Updated: 2026/01/19 02:35:35 by davdiaz-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

/*
	Checks that every argv is numerical and does not contain anything else
*/

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	is_not_numerical(const char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (1);
	while (str[i] != '\0')
	{
		if (!ft_isdigit(str[i]) && !(i == 0 && str[i] == '+')) //solo aceptar signo + al inicio
			return (1);
		i++;
	}
	return (0);
}

int	ft_atoi(const char *str)
{
	int	i;
	int	sign;
	int	result;

	i = 0;
	result = 0;
	sign = 1;
	while ((str[i] >= 9 && str[i] <= 13) || (str[i] == ' '))
		i++;
	if (str[i] == '-')
	{
		sign = -1;
		i++;
	}
	else if (str[i] == '+')
		i++;
	while (str[i] != '\0' && str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (sign * result);
}

void	*ft_calloc(size_t num, size_t size)
{
	unsigned char	*ptr;
	size_t			total_size;
	size_t			i;

	i = 0;
	if (num == 0 || size == 0)
		return ((void *)malloc(0));
	total_size = num * size;
	ptr = (unsigned char *)malloc(total_size);
	if (ptr == NULL)
		return (NULL);
	while (i < total_size)
	{
		ptr[i] = 0;
		i++;
	}
	return ((void *)ptr);
}

unsigned long	ft_strtoi(const char *str)
{
	int			i;
	unsigned long	result; //I ue unsigned long to check if result > INT_MAX. I think if it was just int it would failed to check?

	i = 0;
	result = 0;
	while ((str[i] >= 9 && str[i] <= 13) || (str[i] == ' '))
		i++;
	//if (str[i] == '-') is not gona have this because I'm already checking before
	//	return ((int)ERROR);
	if (str[i] == '+')
		i++;
	while (str[i] != '\0' && str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	if (result > INT_MAX) //I'll stick with INT_MAX since the limit in the eval sheet is 200
		return (0);
	return (result);
}
/*
void	ph_usleep(time_t time)
{
	time_t	start;

	start = get_current_time_ms() + time;
	while (get_current_time_ms() < start)
		usleep(100);
}*/
