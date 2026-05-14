/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 15:46:14 by cschmid           #+#    #+#             */
/*   Updated: 2025/01/27 14:23:27 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

static int	take_forks_even(t_philo *philo)
{
	pthread_mutex_lock(philo->right_fork);
	if (check_simulation_stop(philo))
	{
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	write_status(philo, "has taken a fork");
	pthread_mutex_lock(philo->left_fork);
	if (check_simulation_stop(philo))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	write_status(philo, "has taken a fork");
	return (0);
}

static int	take_forks_odd(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	if (check_simulation_stop(philo))
	{
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	write_status(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	if (check_simulation_stop(philo))
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	write_status(philo, "has taken a fork");
	return (0);
}

int	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
		return (take_forks_even(philo));
	else
		return (take_forks_odd(philo));
}
