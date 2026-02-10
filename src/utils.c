/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 11:44:20 by nchok             #+#    #+#             */
/*   Updated: 2024/08/08 16:53:12 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

long	ft_atol(char *str)
{
	long	results;
	long	sign;

	while (*str == ' ' || *str == '\t')
		str++;
	sign = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign *= -1;
		str++;
	}
	results = 0;
	while (*str >= '0' && *str <= '9')
	{
		results *= 10;
		results += (*str - '0');
		str++;
	}
	return (results * sign);
}

int	ft_strlen(char *str)
{
	int	count;

	if (str == NULL)
		return (0);
	count = 0;
	while (*str)
	{
		count++;
		str++;
	}
	return (count);
}

int	ft_usleep(size_t time, t_philo *philo)
{
	size_t	start;

	start = get_current_time();
	while ((get_current_time() - start) < time && philo_is_dead(philo) != TRUE)
		usleep(500);
	return (0);
}

/*
	gettimeofday will get the timeval structure
	if success, return 0, otherwise negative num
	time.tv_sec -> represent number of whole seconds
	time.tv_usec -> represent number in microseconds
	1 second -> 1 000 000 microseonds
	1 second -> 1 000 miliseconds
	time.tv_sec * 1000 -> convert into milliseconds
	time.tv_usec / 1000 -> convert into milliseconds
	both add up together to calculate the current time in milliseconds
*/
size_t	get_current_time(void)
{
	struct timeval	time;
	size_t			total_time;

	if (gettimeofday(&time, NULL))
		write(2, "gettimeofday() error\n", 22);
	total_time = (time.tv_sec * 1000) + (time.tv_usec / 1000);
	return (total_time);
}

void	print_message(t_philo *philo, char *str, char *color)
{
	size_t	rountine_start_time;

	if (philo_is_dead(philo) != TRUE)
	{
		pthread_mutex_lock(&philo->prog->mutex);
		rountine_start_time = get_current_time() - philo->prog->start_time;
		printf(GREEN "%zu " RESET, rountine_start_time);
		printf(BLUE "%d " RESET, philo->id);
		printf("%s%s\n" RESET, color, str);
		pthread_mutex_unlock(&philo->prog->mutex);
	}
}
