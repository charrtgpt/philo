/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-ijj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 22:58:22 by mait-ijj          #+#    #+#             */
/*   Updated: 2025/08/29 22:58:25 by mait-ijj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_philo
{
	int	n_phil;
	int	t_die;
	int	t_eat;
	int	t_slep;
	int	n_t_eat;
	long long       start_ms;
	int             stop;
	pthread_mutex_t stop_mtx;
    pthread_mutex_t print_mtx; 
}	t_philo;

typedef struct s_phildt
{
	pthread_mutex_t		*rightfork;
	pthread_mutex_t		*leftfork;
	int					id;
	int					nphileat;
	long long			lasteat;
	pthread_t			thread;
	t_philo				*rules;
	pthread_mutex_t		meal_mtx;
}	t_phildt;

typedef struct s_integers
{
	int	i;
	int	j;
	int	ar[5];
}	t_integers;

size_t			ft_strlen(const char *s);
void			ft_isdigits(char *arg, int *status);
void			wr_exit(int *status, char *message);
int				ft_atoi(const char *nptr, int *status);
void			init_struct(int *ar, t_philo *st);
t_phildt		*set_phils(t_philo *rules);
pthread_mutex_t	*init_forks(t_philo *rules);
t_phildt		*init_phils(t_philo *rules, pthread_mutex_t *forks);
void			free_all(t_phildt *philos, t_philo *rules,
					pthread_mutex_t *forks);
void			*philo_routine(void *arg);
long long		get_time_ms(void);
int				launch_monitor(t_phildt *philos, pthread_t *monitor);
int				check_stop(t_phildt *ph);

#endif
