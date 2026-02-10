/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/20 00:28:41 by nchok             #+#    #+#             */
/*   Updated: 2024/08/09 14:15:02 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

/*
	TODO: Norminette
	1 - Number of Philosopher
	2 - Time a Philosopher will Die If He Doesn't Eat (time_to_die)
	3 - Time It takes for a Philosopher To Eat (time_to_eat)
	4 - Time of A Philosopher spent to sleep (time_to_sleep)
	5 - number_of_times_each_philosopher_must_eat [optional]
*/
int	main(int ac, char **av)
{
	t_program	prog;

	if (ac != 5 && ac != 6)
		return (write(2, "Invalid Argument Count!\n", 25));
	if (check_valid_argument(av) == FAILURE)
		return (write(2, "Invalid Argument Content!\n", 27));
	if (init_program(&prog, av) == FAILURE)
		return (write(2, "Initialisation Failed\n", 23));
	start_rountine(&prog);
	join_threads(&prog);
	free_philo_fork(&prog);
	return (0);
}
