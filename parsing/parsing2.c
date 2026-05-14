/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 15:05:05 by chloe             #+#    #+#             */
/*   Updated: 2025/01/23 14:05:50 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

int	check_digit(int argc, char **argv)
{
	int	i;
	int	j;

	i = 1;
	while (i < argc)
	{
		j = 0;
		while (argv[i][j])
		{
			if (ft_isdigit(argv[i][j]) == 0)
			{
				if (!(j == 0 && (argv[i][j] == '-' || argv[i][j] == '+')))
					return (-1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	z_overflow(char **argv)
{
	long	num;
	int		i;

	i = 1;
	while (argv[i])
	{
		num = ft_atol(argv[i]);
		if (num < INTMIN || num > INTMAX)
			return (-1);
		i++;
	}
	return (0);
}

int	check_sign(int argc, char **argv)
{
	int	i;
	int	j;

	i = 1;
	while (i < argc)
	{
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] == '-')
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}
