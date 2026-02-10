/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/16 13:08:35 by nchok             #+#    #+#             */
/*   Updated: 2024/08/12 16:24:39 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include <stdio.h>
// #include <sys/time.h>
// #include <unistd.h>

// /* function to know how much it delays for usleep */
// void	test(void)
// {
// 	struct timeval	start_time;
// 	struct timeval	end_time;
// 	long			requested_sleep_time;
// 	long			actual_sleep_time;
// 	long			total_actual_start;
// 	long			total_actual_end;

// 	requested_sleep_time = 200 * 1000;
// 	gettimeofday(&start_time, NULL);
// 	usleep(requested_sleep_time);
// 	gettimeofday(&end_time, NULL);
// 	total_actual_start = start_time.tv_sec * 1000 + start_time.tv_usec
// 	/ 1000;
// 	total_actual_end = start_time.tv_sec * 1000 + start_time.tv_usec / 1000;
// 	actual_sleep_time = (end_time.tv_sec - start_time.tv_sec) * 1000000
// 		+ (end_time.tv_usec - start_time.tv_usec);
// 	printf("Requested: %ld\n", requested_sleep_time);
// 	printf("Actual: %ld\n", actual_sleep_time);
// }

// int	main(void)
// {
// 	test();
// 	return (0);
// }
