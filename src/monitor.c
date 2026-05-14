/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 19:21:20 by chloe             #+#    #+#             */
/*   Updated: 2025/01/27 17:19:20 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

int	check_philo_death(t_data *data, int i)
{
	size_t	last_meal;
	size_t	current_time;

	pthread_mutex_lock(&data->philos[i].meals_lock);
	last_meal = data->philos[i].last_meal_time;
	pthread_mutex_unlock(&data->philos[i].meals_lock);
	current_time = get_time();
	if (current_time - last_meal > (size_t)data->time_to_die)
	{
		pthread_mutex_lock(&data->philos[i].meals_lock);
		data->philos[i].is_dead = 1;
		pthread_mutex_unlock(&data->philos[i].meals_lock);
		write_status(&data->philos[i], "died");
		pthread_mutex_lock(&data->sim_stop_lock);
		data->simulation_stop = 1;
		pthread_mutex_unlock(&data->sim_stop_lock);
		return (1);
	}
	return (0);
}

int	are_all_philos_done(t_philo *philos, int nbr_philo)
{
	int	i;

	i = 0;
	while (i < nbr_philo)
	{
		pthread_mutex_lock(&philos[i].meals_lock);
		if (philos[i].meals_eaten < philos[i].data->nbr_eat)
		{
			pthread_mutex_unlock(&philos[i].meals_lock);
			return (0);
		}
		pthread_mutex_unlock(&philos[i].meals_lock);
		i++;
	}
	return (1);
}

int	check_all_philos_done(t_data *data)
{
	if (are_all_philos_done(data->philos, data->nbr_philo) == 1)
	{
		pthread_mutex_lock(&data->sim_stop_lock);
		data->simulation_stop = 1;
		pthread_mutex_unlock(&data->sim_stop_lock);
		return (1);
	}
	return (0);
}

void	*monitor_philos(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (1)
	{
		i = 0;
		while (i < data->nbr_philo)
		{
			if (check_philo_death(data, i))
				return (NULL);
			if (data->nbr_eat > 0 && check_all_philos_done(data))
			{
				pthread_mutex_lock(&data->sim_stop_lock);
				data->simulation_stop = 1;
				pthread_mutex_unlock(&data->sim_stop_lock);
				return (NULL);
			}
			i++;
		}
		usleep(100);
	}
}
