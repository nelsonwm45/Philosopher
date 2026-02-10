/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/11 13:39:33 by nchok             #+#    #+#             */
/*   Updated: 2024/08/12 14:17:50 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

/*
	1. Get the starting time of rountine
	2. Create thread for each philo
	3. Join all the thread back
*/
void	start_rountine(t_program *prog)
{
	int	i;

	i = 0;
	prog->start_time = get_current_time();
	begin_monitoring(prog);
	while (i < prog->philo_total_num)
	{
		pthread_create(&prog->philo[i].thread, NULL, &philo_rountine,
			(void *)&prog->philo[i]);
		i++;
	}
}

/*
	1. check if philo ded
	2. philo take forks
	3. if philo ded, unlock right/left fork mutex
	4. philo eats
	5. check ded
	6. philo sleep
	7. check ded
	8. philo thinks
*/
void	*philo_rountine(void *pointer)
{
	t_philo	*philo;

	philo = (t_philo *)pointer;
	while (philo->prog->philo_dead == FALSE)
	{
		if (philo_is_dead(philo) == TRUE)
			return (0);
		philo_takes_forks(philo);
		if (philo_is_dead(philo) == TRUE)
		{
			pthread_mutex_unlock(philo->left_fork);
			pthread_mutex_unlock(philo->right_fork);
			return (0);
		}
		if (philo->fork_count == 2)
			philo_eats(philo);
		if (philo_is_dead(philo) == TRUE)
			return (0);
		philo_sleeps(philo);
		if (philo_is_dead(philo) == TRUE)
			return (0);
		philo_thinks(philo);
	}
	return (0);
}

void	join_threads(t_program *prog)
{
	int	i;

	i = 0;
	while (i < prog->philo_total_num)
	{
		pthread_join(prog->philo[i].thread, NULL);
		i++;
	}
	pthread_join(prog->monitor_thread, NULL);
	printf("\n" BLUE "The simulation has ended" RESET "\n");
}
