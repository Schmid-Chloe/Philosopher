/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chloe <chloe@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 11:06:05 by cschmid           #+#    #+#             */
/*   Updated: 2025/01/27 12:21:19 by chloe            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

int	check_simulation_stop(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->sim_stop_lock);
	if (philo->data->simulation_stop == 1)
	{
		pthread_mutex_unlock(&philo->data->sim_stop_lock);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->sim_stop_lock);
	return (0);
}

void	precise_usleep(t_philo *philo, int duration_ms)
{
	size_t	start_time;
	size_t	current_time;

	start_time = get_time();
	current_time = start_time;
	while (current_time - start_time < (size_t)duration_ms)
	{
		usleep(100);
		pthread_mutex_lock(&philo->data->sim_stop_lock);
		if (philo->data->simulation_stop)
		{
			pthread_mutex_unlock(&philo->data->sim_stop_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->data->sim_stop_lock);
		current_time = get_time();
	}
}

void	ft_usleep(size_t time_in_ms)
{
	size_t	start;

	start = get_time();
	while ((get_time() - start) < time_in_ms)
		usleep(50);
}

void	*ft_memset(void *str, int c, size_t n)
{
	size_t			i;
	char			*sstr;

	sstr = (char *) str;
	i = 0;
	while (i < n)
	{
		sstr[i] = c;
		i++;
	}
	return (str);
}
