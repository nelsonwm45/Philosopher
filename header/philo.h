/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nchok <nchok@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 11:24:17 by nchok             #+#    #+#             */
/*   Updated: 2024/08/09 13:44:20 by nchok            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

# define FAILURE 0
# define SUCCESS 1
# define TRUE 1
# define FALSE 0

# ifndef MAX_PHILO
#  define MAX_PHILO 200
# endif

# define RESET "\x1B[0m"
# define RED "\x1B[31m"
# define GREEN "\x1B[32m"
# define YELLOW "\x1B[33m"
# define BLUE "\x1B[34m"
# define MAGENTA "\x1B[35m"
# define CYAN "\x1B[36m"
# define WHITE "\x1B[37m"
# define BRIGHT_YELLOW "\x1B[93m"
# define BRIGHT_CYAN "\x1B[96m"

typedef struct s_program	t_program;

typedef struct s_philo
{
	pthread_t				thread;
	int						id;
	t_program				*prog;
	int						philo_total_num;
	size_t					time_to_die;
	size_t					time_to_eat;
	size_t					time_to_sleep;
	int						meals_needed;
	pthread_mutex_t			*left_fork;
	pthread_mutex_t			*right_fork;
	int						meal_eaten;
	int						last_meal;
	int						fork_count;
}							t_philo;

typedef struct s_program
{
	int						philo_total_num;
	size_t					time_to_die;
	size_t					time_to_eat;
	size_t					time_to_sleep;
	int						meals_needed;
	int						philo_dead;
	int						philo_complete_eating;
	size_t					start_time;
	pthread_mutex_t			*fork_mutex;
	int						total_fork;
	pthread_mutex_t			mutex;
	pthread_mutex_t			take_fork_mutex;
	pthread_t				monitor_thread;
	t_philo					*philo;
}							t_program;

/* Check Parsing */
int							check_valid_argument(char **av);
int							valid_num(char *str);
int							not_num(char *str);

/* Initialisation */
int							init_program(t_program *prog, char **av);
int							init_mutex(t_program *prog);
int							init_all_philo(t_program *prog);

/* Joining Threads */
void						join_threads(t_program *prog);

/* Routine */
void						start_rountine(t_program *prog);
void						*philo_rountine(void *pointer);

int							philo_takes_forks(t_philo *philo);
int							takes_first_fork(t_philo *philo,
								pthread_mutex_t *fork1);
int							takes_second_fork(t_philo *philo,
								pthread_mutex_t *fork1, pthread_mutex_t *fork2);
void						philo_eats(t_philo *philo);
void						philo_sleeps(t_philo *philo);
void						philo_thinks(t_philo *philo);

/* Death Check Utilies */
int							philo_is_dead(t_philo *philo);

/* Monitor */
void						begin_monitoring(t_program *prog);
void						*monitoring_routine(void *arg);
int							check_if_philo_die(t_program *prog);
int							check_if_all_meals_eaten(t_program *prog);

/* Free */
void						free_philo_fork(t_program *prog);

/* Utilities */
void						print_message(t_philo *philo, char *str,
								char *color);
int							ft_strlen(char *str);
long						ft_atol(char *str);
int							numlen(long num);
int							ft_usleep(size_t time, t_philo *philo);
size_t						get_current_time(void);

#endif
