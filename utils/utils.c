/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 14:56:35 by chloe             #+#    #+#             */
/*   Updated: 2025/01/27 14:43:16 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

int	write_error(char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	write(2, "Error: ", 7);
	write(2, str, len);
	write(2, "\n", 1);
	return (1);
}

int	ft_atoi(const char *s1)
{
	int		i;
	long	nb;
	int		sign;

	i = 0;
	nb = 0;
	sign = 1;
	while (s1[i] == ' ' || (s1[i] >= '\t' && s1[i] <= '\r'))
		i++;
	if (s1[i] == '-')
		sign = -1;
	if (s1[i] == '+' || s1[i] == '-')
		i++;
	while (s1[i] >= '0' && s1[i] <= '9')
	{
		nb = nb * 10 + (s1[i] - '0');
		if ((sign == 1 && nb > INTMAX) || (sign == -1 && - nb < INTMIN))
			return (-1);
		i++;
	}
	return ((int)(nb * sign));
}

size_t	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	cleanup(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	if (!data)
		return ;
	while (i < data->nbr_philo)
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&philos[i].meals_lock);
		i++;
	}
	pthread_mutex_destroy(&data->sim_stop_lock);
	pthread_mutex_destroy(&data->write_lock);
	free(data->forks);
	free(philos);
	free(data);
}

void	write_status(t_philo *philo, const char *status)
{
	size_t	current_time;

	current_time = get_time() - philo->data->start_time;
	pthread_mutex_lock(&philo->data->write_lock);
	printf("%zu %d %s\n", current_time, philo->id, status);
	pthread_mutex_unlock(&philo->data->write_lock);
}
