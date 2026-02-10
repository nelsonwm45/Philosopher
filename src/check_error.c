/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 15:08:25 by nchok             #+#    #+#             */
/*   Updated: 2024/08/05 17:05:45 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

/*

*/
int	check_valid_argument(char **av)
{
	int	i;

	i = 1;
	if (ft_atol(av[i]) > MAX_PHILO)
		return (FAILURE);
	while (av[i] && i <= 4)
	{
		if (not_num(av[i]) == TRUE)
			return (FAILURE);
		if (valid_num(av[i]) == FALSE)
			return (FAILURE);
		i++;
	}
	if (av[i] && i == 5)
	{
		printf("Am I here?\n");
		if (not_num(av[i]) == TRUE)
			return (FAILURE);
		if (valid_num(av[i]) == FALSE)
			return (FAILURE);
	}
	return (TRUE);
}

int	numlen(long num)
{
	int	len;

	len = 0;
	while (num != 0)
	{
		num /= 10;
		len++;
	}
	return (len);
}

/*
	Only allow num that is within Integer Area
	Handle the number that is bigger than long
*/
int	valid_num(char *str)
{
	long	nbr;
	long	len_str;

	nbr = ft_atol(str);
	if (nbr <= 0)
	{
		write(2, "Negative number & 0 is not allowed\n", 36);
		return (FALSE);
	}
	len_str = (long)ft_strlen(str);
	if (len_str >= numlen(LONG_MAX))
	{
		write(2, "Big number is spotted!\n", 24);
		return (FALSE);
	}
	if (nbr >= INT_MAX || nbr <= INT_MIN)
	{
		write(2, "Invalid number\n", 16);
		return (FALSE);
	}
	return (TRUE);
}

int	not_num(char *str)
{
	while (*str != '\0')
	{
		if (!(*str >= '0' && *str <= '9'))
			return (TRUE);
		str++;
	}
	return (FALSE);
}
