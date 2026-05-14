/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_philo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 17:48:51 by chloe             #+#    #+#             */
/*   Updated: 2025/01/27 11:13:32 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

int	check_data(t_data *data)
{
	if (data == NULL || data->forks == NULL || data->nbr_philo <= 0)
	{
		write(2, "Error: Invalid data or forks\n", 29);
		return (0);
	}
	return (1);
}

t_philo	*allocate_philosophers(t_data *data)
{
	t_philo	*philos;

	philos = malloc(sizeof(t_philo) * data->nbr_philo);
	if (!philos)
	{
		write(2, "Error: Failed to allocate memory for philosophers\n", 50);
		return (NULL);
	}
	ft_memset(philos, 0, sizeof(t_philo) * data->nbr_philo);
	return (philos);
}

int	initialize_philosopher(t_philo *philos, t_data *data, int i)
{
	if (i >= data->nbr_philo)
	{
		printf("Error: Trying to initialize philosopher beyond limit\n");
		return (0);
	}
	philos[i].id = i + 1;
	philos[i].meals_eaten = 0;
	philos[i].last_meal_time = get_time();
	philos[i].left_fork = &data->forks[i];
	philos[i].right_fork = &data->forks[(i + 1) % data->nbr_philo];
	philos[i].data = data;
	philos[i].write_lock = &data->write_lock;
	if (pthread_mutex_init(&philos[i].meals_lock, NULL) != 0)
		return (0);
	return (1);
}

int	init_philosophers_threads(t_philo *philos, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		if (!initialize_philosopher(philos, data, i))
		{
			printf("Failed to initialize philosopher %d\n", i + 1);
			return (0);
		}
		i++;
	}
	return (1);
}

t_philo	*init_philos(t_data *data)
{
	t_philo	*philos;

	if (!check_data(data))
		return (NULL);
	philos = allocate_philosophers(data);
	if (!philos)
		return (NULL);
	if (!init_philosophers_threads(philos, data))
	{
		free(philos);
		return (NULL);
	}
	data->philos = philos;
	return (philos);
}
