/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-ijj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 23:20:00 by mait-ijj          #+#    #+#             */
/*   Updated: 2025/09/07 23:20:03 by mait-ijj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000LL + tv.tv_usec / 1000);
}

long long	timestamp_ms(long long start)
{
	return (get_time_ms() - start);
}

void	ft_usleep(long long ms, t_philo *rules)
{
	long long	start;

	start = get_time_ms();
	while (get_time_ms() - start < ms)
	{
		pthread_mutex_lock(&rules->stop_mtx);
		if (rules->stop)
		{
			pthread_mutex_unlock(&rules->stop_mtx);
			break ;
		}
		pthread_mutex_unlock(&rules->stop_mtx);
		usleep(100);
	}
}

void	take_left_fork(t_phildt *ph)
{
	pthread_mutex_lock(ph->leftfork);
	if(check_stop(ph))
	{
		pthread_mutex_unlock(ph->leftfork);
		return ;
	}
	pthread_mutex_lock(&ph->rules->print_mtx);
	printf("%lld %d has taken a fork\n",
		timestamp_ms(ph->rules->start_ms), ph->id);
	pthread_mutex_unlock(&ph->rules->print_mtx);
	if(ph->rules->n_phil == 1)
		ph->rules->stop = 1;
	if(check_stop(ph))
	{
		pthread_mutex_unlock(ph->leftfork);
		return ;
	}
}

void	take_right_fork(t_phildt *ph)
{
	if(check_stop(ph))
		return ;
	pthread_mutex_lock(ph->rightfork);
	if(check_stop(ph))
	{
		pthread_mutex_unlock(ph->rightfork);
		return ;
	}
	pthread_mutex_lock(&ph->rules->print_mtx);
	printf("%lld %d has taken a fork\n",
		timestamp_ms(ph->rules->start_ms), ph->id);
	pthread_mutex_unlock(&ph->rules->print_mtx);
}

void	phil_eat(t_phildt *ph)
{
	pthread_mutex_lock(&ph->meal_mtx);
	if(check_stop(ph))
	{
		pthread_mutex_unlock(&ph->meal_mtx);
		return ;
	}
	ph->lasteat = get_time_ms();
	ph->nphileat++;
	pthread_mutex_unlock(&ph->meal_mtx);
	pthread_mutex_lock(&ph->rules->print_mtx);
	printf("%lld %d is eating\n", timestamp_ms(ph->rules->start_ms), ph->id);
	pthread_mutex_unlock(&ph->rules->print_mtx);
	ft_usleep(ph->rules->t_eat, ph->rules);
}

void	phil_sleep(t_phildt *ph)
{
	pthread_mutex_lock(&ph->rules->print_mtx);
	if(check_stop(ph))
	{
		pthread_mutex_unlock(&ph->rules->print_mtx);
		return ;
	}
	printf("%lld %d is sleeping\n", timestamp_ms(ph->rules->start_ms), ph->id);
	pthread_mutex_unlock(&ph->rules->print_mtx);
	ft_usleep(ph->rules->t_slep, ph->rules);
}

void	phil_think(t_phildt *ph)
{
	pthread_mutex_lock(&ph->rules->print_mtx);
	if(check_stop(ph))
	{
		pthread_mutex_unlock(&ph->rules->print_mtx);
		return ;
	}
	printf("%lld %d is thinking\n", timestamp_ms(ph->rules->start_ms), ph->id);
	pthread_mutex_unlock(&ph->rules->print_mtx);
}

int	check_stop(t_phildt *ph)
{
	pthread_mutex_lock(&ph->rules->stop_mtx);
	if (ph->rules->stop == 1)
	{
		pthread_mutex_unlock(&ph->rules->stop_mtx);
		return (1);
	}
	pthread_mutex_unlock(&ph->rules->stop_mtx);
	return (0);
}

void take_forks(t_phildt *ph)
{
	if (ph->id % 2 == 0)
	{
		take_right_fork(ph);
		take_left_fork(ph);
	}
	else
	{
		take_left_fork(ph);
		take_right_fork(ph);
	}
}

void	*philo_routine(void *arg)
{
	t_phildt	*ph;

	ph = (t_phildt *)arg;
	while (1)
	{
		if(check_stop(ph))
			break ;
		take_forks(ph);
		phil_eat(ph);
		pthread_mutex_unlock(ph->rightfork);
		pthread_mutex_unlock(ph->leftfork);
		if (ph->rules->n_t_eat > 0 && ph->nphileat >= ph->rules->n_t_eat)
			break;
		phil_sleep(ph);
		phil_think(ph);
	}
	return (NULL);
}

int	check_death(t_phildt *ph)
{
	long long	since_last;

	pthread_mutex_lock(&ph->meal_mtx);
	since_last = get_time_ms() - ph->lasteat;
	pthread_mutex_unlock(&ph->meal_mtx);
	if (since_last > ph->rules->t_die)
	{
		pthread_mutex_lock(&ph->rules->print_mtx);
		printf("%lld %d died\n",
			timestamp_ms(ph->rules->start_ms), ph->id);
		pthread_mutex_unlock(&ph->rules->print_mtx);
		pthread_mutex_lock(&ph->rules->stop_mtx);
		ph->rules->stop = 1;
		pthread_mutex_unlock(&ph->rules->stop_mtx);
		return (1);
	}
	return (0);
}

int	all_have_eaten(t_phildt *philos, t_philo *rules)
{
	int	i;
	int	full;

	if (rules->n_t_eat <= 0)
		return (0);
	full = 1;
	i = 0;
	while (i < rules->n_phil)
	{
		pthread_mutex_lock(&philos[i].meal_mtx);
		if (philos[i].nphileat < rules->n_t_eat)
			full = 0;
		pthread_mutex_unlock(&philos[i].meal_mtx);
		if (full == 0)
			return (0);
		i++;
	}
	pthread_mutex_lock(&rules->stop_mtx);
	rules->stop = 1;
	pthread_mutex_unlock(&rules->stop_mtx);
	return (1);
}

void	*ft_monitor(void *arg)
{
	t_phildt	*philos;
	t_philo		*rules;
	int			i;

	philos = (t_phildt *)arg;
	rules = philos[0].rules;
	while (1)
	{
		i = 0;
		while (i < rules->n_phil)
		{
			if (check_death(&philos[i]))
				return (NULL);
			i++;
		}
		if (all_have_eaten(philos, rules))
			return (NULL);
		usleep(100);
	}
	return (NULL);
}

int launch_monitor(t_phildt *philos, pthread_t *monitor)
{
    if (pthread_create(monitor, NULL, ft_monitor, philos) != 0)
        return (1);
    return (0);
}