/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/11 11:48:20 by nchok             #+#    #+#             */
/*   Updated: 2024/08/12 14:16:26 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

/*
	1 - Number of Philosopher
	2 - Time a Philosopher will Die If He Doesn't Eat (time_to_die)
	3 - Time It takes for a Philosopher To Eat (time_to_eat)
	4 - Time of A Philosopher spent to sleep (time_to_sleep)
	5 - number_of_times_each_philosopher_must_eat [optional]
*/
int	init_program(t_program *prog, char **av)
{
	prog->philo_total_num = (int)ft_atol(av[1]);
	prog->time_to_die = (int)ft_atol(av[2]);
	prog->time_to_eat = (int)ft_atol(av[3]);
	prog->time_to_sleep = (int)ft_atol(av[4]);
	if (av[5])
		prog->meals_needed = (int)ft_atol(av[5]);
	else
		prog->meals_needed = -1;
	prog->philo_complete_eating = 0;
	prog->total_fork = 0;
	prog->philo_dead = FALSE;
	if (init_mutex(prog) == FAILURE)
		return (FAILURE);
	if (init_all_philo(prog) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

/*
	malloc mutex for each fork
	init all of the fork mutex
	init general mutex
*/
int	init_mutex(t_program *prog)
{
	int	i;

	prog->fork_mutex = malloc(sizeof(pthread_mutex_t) * prog->philo_total_num);
	if (!prog->fork_mutex)
		return (FAILURE);
	i = 0;
	while (i < prog->philo_total_num)
	{
		pthread_mutex_init(&prog->fork_mutex[i], NULL);
		prog->total_fork++;
		i++;
	}
	pthread_mutex_init(&prog->mutex, NULL);
	pthread_mutex_init(&prog->take_fork_mutex, NULL);
	return (SUCCESS);
}

int	init_all_philo(t_program *prog)
{
	int	i;

	prog->philo = malloc(sizeof(t_philo) * prog->philo_total_num);
	if (!prog->philo)
		return (FAILURE);
	i = 0;
	while (i < prog->philo_total_num)
	{
		prog->philo[i].id = i + 1;
		prog->philo[i].prog = prog;
		prog->philo[i].right_fork = &prog->fork_mutex[i];
		prog->philo[i].left_fork = &prog->fork_mutex[(i + 1)
			% prog->philo_total_num];
		prog->philo[i].philo_total_num = prog->philo_total_num;
		prog->philo[i].time_to_die = prog->time_to_die;
		prog->philo[i].time_to_eat = prog->time_to_eat;
		prog->philo[i].time_to_sleep = prog->time_to_sleep;
		prog->philo[i].meals_needed = prog->meals_needed;
		prog->philo[i].meal_eaten = 0;
		prog->philo[i].last_meal = 0;
		prog->philo[i].fork_count = 0;
		i++;
	}
	return (SUCCESS);
}
