/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/08 10:21:33 by nchok             #+#    #+#             */
/*   Updated: 2024/08/12 16:25:21 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

int	takes_second_fork(t_philo *philo, pthread_mutex_t *fork1,
		pthread_mutex_t *fork2)
{
	if (pthread_mutex_lock(fork1) == 0 && philo_is_dead(philo) == FALSE)
	{
		print_message(philo, "has taken a fork", YELLOW);
		philo->fork_count++;
		return (TRUE);
	}
	else
	{
		pthread_mutex_unlock(fork2);
		philo->fork_count--;
		return (FALSE);
	}
}

int	takes_first_fork(t_philo *philo, pthread_mutex_t *fork1)
{
	if (pthread_mutex_lock(fork1) == 0)
	{
		print_message(philo, "has taken a fork", YELLOW);
		philo->fork_count++;
		if (philo->philo_total_num == 1)
		{
			ft_usleep(philo->time_to_die, philo);
			pthread_mutex_unlock(philo->right_fork);
			return (0);
		}
		return (TRUE);
	}
	else
		return (FALSE);
}
