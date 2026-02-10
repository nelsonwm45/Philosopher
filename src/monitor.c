/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/16 16:48:38 by nchok             #+#    #+#             */
/*   Updated: 2024/08/12 14:16:46 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

int	check_if_philo_die(t_program *prog)
{
	int		i;
	size_t	runtime;

	i = 0;
	runtime = 0;
	while (i < prog->philo_total_num)
	{
		runtime = get_current_time() - prog->start_time;
		if (runtime > prog->philo[i].time_to_die)
		{
			prog->philo_dead = TRUE;
			printf(RED "%zu %d died" RESET "\n", runtime, prog->philo[i].id);
			return (TRUE);
		}
		i++;
	}
	return (FALSE);
}

int	check_if_all_meals_eaten(t_program *prog)
{
	if (prog->meals_needed == -1)
		return (FALSE);
	if (prog->philo_complete_eating == prog->philo_total_num)
	{
		prog->philo_dead = TRUE;
		printf(GREEN "All philo has eaten %d meals" RESET "\n",
			prog->meals_needed);
		return (TRUE);
	}
	return (FALSE);
}

void	*monitoring_routine(void *arg)
{
	t_program	*prog;

	prog = (t_program *)arg;
	while (1)
	{
		pthread_mutex_lock(&prog->mutex);
		if (check_if_philo_die(prog) == TRUE
			|| check_if_all_meals_eaten(prog) == TRUE)
		{
			usleep(10);
			pthread_mutex_unlock(&prog->mutex);
			return (NULL);
		}
		pthread_mutex_unlock(&prog->mutex);
		usleep(10);
	}
}

void	begin_monitoring(t_program *prog)
{
	pthread_create(&prog->monitor_thread, NULL, &monitoring_routine, prog);
	return ;
}

void	free_philo_fork(t_program *prog)
{
	free(prog->philo);
	free(prog->fork_mutex);
}
