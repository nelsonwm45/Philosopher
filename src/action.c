/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/11 17:29:47 by nchok             #+#    #+#             */
/*   Updated: 2024/08/09 14:12:03 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

int	philo_is_dead(t_philo *philo)
{
	pthread_mutex_lock(&philo->prog->mutex);
	if (philo->prog->philo_dead == TRUE)
	{
		pthread_mutex_unlock(&philo->prog->mutex);
		return (TRUE);
	}
	pthread_mutex_unlock(&philo->prog->mutex);
	return (FALSE);
}

// int	philo_takes_forks(t_philo *philo)
// {
// 	// if (philo->id % 2 == 0)
// 	// 	pthread_mutex_lock(&philo->left_fork);
// 	// else
// 	// 	pthread_mutex_lock(&philo->right_fork);
// 	// if (philo_is_dead(philo) == FALSE)
// 	// 	print_message(philo, "has taken a fork");
// 	if (philo->id % 2 == 0)
// 	{

// 		if (pthread_mutex_lock(&philo->left_fork) == 0
// 			&& philo_is_dead(philo) == FALSE)
// 			print_message(philo, "has taken a fork");
// 		if (pthread_mutex_lock(&philo->right_fork) != 0)
// 		{
// 			pthread_mutex_unlock(&philo->left_fork);
// 			return (1);
// 		}
// 		if (philo_is_dead(philo) == FALSE
// 			&& pthread_mutex_lock(&philo->right_fork) == 0)
// 			print_message(philo, "has taken a fork");
// 	}
// 	else
// 	{
// 		if (pthread_mutex_lock(&philo->right_fork) == 0
// 			&& philo_is_dead(philo) == FALSE)
// 			print_message(philo, "has taken a fork");
// 		if (pthread_mutex_lock(&philo->left_fork) != 0)
// 		{
// 			pthread_mutex_unlock(&philo->right_fork);
// 			return (1);
// 		}
// 		if (philo_is_dead(philo) == FALSE
// 			&& pthread_mutex_lock(&philo->left_fork) == 0)
// 			print_message(philo, "has taken a fork");
// 	}
// 	return (0);
// }

/*
	Assigning Even and Odd ID takes different to prevent deadlock
	Accessing the first fork
		->Even Philo ID takes left fork
		->Odd Philo ID takes right fork
		If the philo is not dead, then print message philo has taken a fork
	Accessing the second fork
		->Even ID lock right fork
			->If unsuccessful, return the first fork
			->If successful & philo not dead, took the second fork
		->Odd ID lock left fork
			->If unsuccessful, return the first fork
			->If successful & philo not dead, took the second fork
*/
int	philo_takes_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		if (takes_first_fork(philo, philo->right_fork) == TRUE)
			takes_second_fork(philo, philo->left_fork, philo->right_fork);
		else
			return (0);
	}
	else
	{
		if (takes_first_fork(philo, philo->left_fork) == TRUE)
			takes_second_fork(philo, philo->right_fork, philo->left_fork);
		else
			return (0);
	}
	return (1);
}

/*
	philo start eating
	lock mutex
	update last meal from current time to start time
	update philo's new dead time (last meal + time_to_die)
	unlock mutex to let other philo to proceed
	let philo eat using ft_usleep(time to eat)
	lock the mutex again to update the meal eaten
	update the meals eaten + 1
	unlock the mutex again
	after finished eating, return both forks
*/
void	philo_eats(t_philo *philo)
{
	size_t	time;
	size_t	start;
	size_t	end;

	print_message(philo, "is eating", GREEN);
	pthread_mutex_lock(&philo->prog->mutex);
	philo->last_meal = get_current_time() - philo->prog->start_time;
	philo->time_to_die = philo->last_meal + philo->prog->time_to_die;
	time = get_current_time() - philo->prog->start_time;
	pthread_mutex_unlock(&philo->prog->mutex);
	start = get_current_time() - philo->prog->start_time;
	ft_usleep(philo->time_to_eat, philo);
	end = get_current_time() - philo->prog->start_time;
	pthread_mutex_lock(&philo->prog->mutex);
	if (philo->meals_needed != -1)
	{
		philo->meal_eaten++;
		if (philo->meal_eaten == philo->meals_needed)
			philo->prog->philo_complete_eating++;
	}
	pthread_mutex_unlock(&philo->prog->mutex);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
	philo->fork_count = 0;
}

void	philo_sleeps(t_philo *philo)
{
	print_message(philo, "is sleeping", BRIGHT_YELLOW);
	ft_usleep(philo->time_to_sleep, philo);
}

void	philo_thinks(t_philo *philo)
{
	print_message(philo, "is thinking", BRIGHT_CYAN);
}
