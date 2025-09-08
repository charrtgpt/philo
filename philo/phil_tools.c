/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phil_tools.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-ijj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 05:45:43 by mait-ijj          #+#    #+#             */
/*   Updated: 2025/09/03 05:45:46 by mait-ijj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

pthread_mutex_t	*init_forks(t_philo *rules)
{
	pthread_mutex_t	*forks;
	int				i;

	forks = malloc(sizeof(pthread_mutex_t) * rules->n_phil);
	if (!forks)
		return (NULL);
	i = 0;
	while (i < rules->n_phil)
	{
		if (pthread_mutex_init(&forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&forks[i]);
			free(forks);
			return (NULL);
		}
		i++;
	}
	return (forks);
}

t_phildt	*init_phils(t_philo *rules, pthread_mutex_t *forks)
{
	t_phildt	*dt;
	int			i;

	dt = malloc(sizeof(t_phildt) * rules->n_phil);
	if (!dt)
	{
		free(forks);
		return (NULL);
	}
	i = 0;
	while (i < rules->n_phil)
	{
		dt[i].id = i + 1;
		dt[i].nphileat = 0;
		dt[i].lasteat = get_time_ms();
		dt[i].leftfork = &forks[i];
		dt[i].rightfork = &forks[(i + 1) % rules->n_phil];
		dt[i].rules = rules;
		pthread_mutex_init(&dt[i].meal_mtx, NULL);
		i++;
	}
	pthread_mutex_init(&rules->stop_mtx, NULL);
	pthread_mutex_init(&rules->print_mtx, NULL);
	return (dt);
}

void	free_all(t_phildt *philos, t_philo *rules,
			pthread_mutex_t *forks)
{
	int	i;

	if (forks)
	{
		i = 0;
		while (i < rules->n_phil)
		{
			pthread_mutex_destroy(&forks[i]);
			i++;
		}
		free(forks);
	}
	if (philos)
	{
		i = 0;
		while (i < rules->n_phil)
		{
			pthread_mutex_destroy(&philos[i].meal_mtx);
			i++;
		}
		pthread_mutex_destroy(&rules->stop_mtx);
		pthread_mutex_destroy(&rules->print_mtx);
		free(philos);
	}
}
