/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 14:44:16 by chloe             #+#    #+#             */
/*   Updated: 2025/01/27 11:08:14 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./Includes/philosopher.h"

int	init_all(int argc, char **argv, t_data **data, t_philo **philos)
{
	*data = init_data(argc, argv);
	if (!*data)
	{
		write_error("Error: Failed to initialize data\n");
		return (1);
	}
	*philos = init_philos(*data);
	if (!*philos)
	{
		write_error("Error: Failed to initialize philosophers\n");
		return (1);
	}
	return (0);
}

int	initialize(int argc, char **argv, t_data **data, t_philo **philos)
{
	if (argc < 5 || argc > 6)
	{
		write_error("Error: Invalid number of arguments");
		return (1);
	}
	if (parsing_arg(argc, argv) != 0)
		return (-1);
	if (init_all(argc, argv, data, philos) != 0)
		return (1);
	return (0);
}

// Lance les threads des philosophes et du moniteur, puis les rejoint.
int	manage_threads(t_data *data, t_philo *philos, pthread_t monitor_thread)
{
	int	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		if (pthread_create(&philos[i].thread, NULL, philo_routine,
				&philos[i]) != 0)
		{
			write_error("Error: Failed to create philosopher thread\n");
			cleanup(data, philos);
			return (1);
		}
		i++;
	}
	i = 0;
	while (i < data->nbr_philo)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor_thread, NULL);
	return (0);
}

int	setup_simulation(int argc, char **argv, t_data **data, t_philo **philos)
{
	if (initialize(argc, argv, data, philos) != 0)
		return (1);
	if ((*data)->nbr_philo == 1)
	{
		printf("1 is thinking\n");
		usleep((*data)->time_to_die * 100);
		printf("%zu 1 died\n", get_time() - (*data)->start_time);
		cleanup(*data, *philos);
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_data		*data;
	t_philo		*philos;
	pthread_t	monitor_thread;

	data = NULL;
	philos = NULL;
	if (setup_simulation(argc, argv, &data, &philos) != 0)
		return (1);
	if (pthread_create(&monitor_thread, NULL, monitor_philos,
			(void *)data) != 0)
	{
		write_error("Error: Failed to create monitor thread\n");
		cleanup(data, philos);
		return (1);
	}
	if (manage_threads(data, philos, monitor_thread) != 0)
	{
		cleanup(data, philos);
		return (1);
	}
	cleanup(data, philos);
	return (0);
}
