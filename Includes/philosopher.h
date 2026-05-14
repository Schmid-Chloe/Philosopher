/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 15:43:50 by cschmid           #+#    #+#             */
/*   Updated: 2025/01/27 11:24:14 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHER_H
# define PHILOSOPHER_H

# define INTMIN -2147483648
# define INTMAX 2147483647

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	size_t			last_meal_time;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	*write_lock;
	pthread_mutex_t	meals_lock;
	struct s_data	*data;
	pthread_t		thread;
	int				is_dead;

}					t_philo;

typedef struct s_data
{
	int				nbr_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				nbr_eat;
	int				time_think;
	size_t			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	write_lock;
	t_philo			*philos;
	int				simulation_stop;
	pthread_mutex_t	sim_stop_lock;
	int				*is_eating;
}					t_data;

// Parsing
int					parsing_arg(int argc, char **argv);
int					check_digit(int argc, char **argv);
int					z_overflow(char **argv);
int					check_sign(int argc, char **argv);
void				*ft_memset(void *str, int c, size_t n);

// structs
t_data				*init_data(int argc, char **argv);
void				free_all(t_data *data);
void				cleanup(t_data *data, t_philo *philos);
t_philo				*init_philos(t_data *data);

// Utils
int					write_error(char *str);
int					ft_isdigit(int c);
long				ft_atol(const char *str);
void				ft_putstr_fd(char *s, int fd);
int					ft_atoi(const char *s1);
size_t				ft_strlen(const char *str);
size_t				get_time(void);
void				ft_usleep(size_t time_in_ms);

// philo
void				precise_usleep(t_philo *philo, int duration_ms);
void				write_status(t_philo *philo, const char *status);
void				*monitor_philos(void *arg);

// routine
int					check_simulation_stop(t_philo *philo);
void				*philo_routine(void *arg);
int					take_forks(t_philo *philo);

#endif