/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 21:19:34 by chloe             #+#    #+#             */
/*   Updated: 2025/01/27 17:19:45 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

int	manage_forks(t_philo *philo)
{
	if (take_forks(philo))
		return (1);
	pthread_mutex_lock(&philo->meals_lock);
	if ((philo->data->nbr_eat > 0 && philo->meals_eaten >= philo->data->nbr_eat)
		|| (check_simulation_stop(philo) == 1))
	{
		pthread_mutex_unlock(&philo->meals_lock);
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->meals_lock);
	write_status(philo, "is eating");
	precise_usleep(philo, philo->data->time_to_eat);
	pthread_mutex_lock(&philo->meals_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meals_lock);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
	return (0);
}

void	philo_thinking(t_data *data)
{
	if (data->time_to_eat >= data->time_to_sleep)
		ft_usleep(data->time_to_eat - data->time_to_sleep + 1);
}

int	philosopher_cycle(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (manage_forks(philo))
		return (1);
	write_status(philo, "is sleeping");
	precise_usleep(philo, philo->data->time_to_sleep);
	write_status(philo, "is thinking");
	philo_thinking(data);
	return (0);
}

void	philosopher_actions(t_philo *philo)
{
	while (1)
	{
		pthread_mutex_lock(&philo->meals_lock);
		pthread_mutex_lock(&philo->data->sim_stop_lock);
		if (philo->data->simulation_stop || philo->is_dead)
		{
			pthread_mutex_unlock(&philo->data->sim_stop_lock);
			pthread_mutex_unlock(&philo->meals_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->data->sim_stop_lock);
		pthread_mutex_unlock(&philo->meals_lock);
		if (philosopher_cycle(philo))
			break ;
		if (check_simulation_stop(philo))
			break ;
	}
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(100);
	philosopher_actions(philo);
	return (NULL);
}
