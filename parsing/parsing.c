/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cschmid <cschmid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 14:51:07 by chloe             #+#    #+#             */
/*   Updated: 2025/01/27 17:27:56 by cschmid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/philosopher.h"

int	basic_checks(int argc, char **argv)
{
	if (check_digit(argc, argv) == -1)
	{
		ft_putstr_fd("Error : Only digit required \n", 2);
		return (1);
	}
	if (z_overflow(argv) == -1)
	{
		ft_putstr_fd("Error : overflow detected\n", 2);
		return (1);
	}
	if (check_sign(argc, argv) == -1)
	{
		ft_putstr_fd("Error : negative sign detected\n", 2);
		return (1);
	}
	return (0);
}

int	parsing_arg(int argc, char **argv)
{
	if (basic_checks(argc, argv) != 0)
		return (1);
	if (ft_atoi(argv[1]) > 200 || ft_atoi(argv[1]) < 1)
	{
		ft_putstr_fd("Error : Number of philosophers > 1.\n", 2);
		return (1);
	}
	if (argc == 6 && ft_atoi(argv[5]) == 0)
	{
		ft_putstr_fd("Error :  philosophers need to eat.\n", 2);
		return (1);
	}
	return (0);
}
