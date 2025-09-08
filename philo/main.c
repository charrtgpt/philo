/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-ijj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:31:49 by mait-ijj          #+#    #+#             */
/*   Updated: 2025/08/29 19:31:52 by mait-ijj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	pars(int ac, char **av, t_philo *st, int *status)
{
	t_integers	cl;

	cl.i = 1;
	cl.j = 0;
	cl.ar[4] = -1;
	if (!av)
	{
		wr_exit(status, "invalid args\n");
		return ;
	}
	if (ac == 5 || ac == 6)
	{
		while (av[cl.i])
		{
			ft_isdigits(av[cl.i], status);
			if (ft_atoi(av[cl.i], status) < 1 && *status == 0)
				wr_exit(status, "use absolutely positive numbers\n");
			cl.ar[cl.j] = ft_atoi(av[cl.i], status);
			cl.j++;
			cl.i++;
		}
		init_struct(cl.ar, st);
	}
	else
		wr_exit(status, "invalid args number\n");
}

t_phildt	*set_phils(t_philo *rules)
{
	pthread_mutex_t	*forks;
	t_phildt		*dt;

	forks = init_forks(rules);
	if (!forks)
		return (NULL);
	dt = init_phils(rules, forks);
	if (!dt)
		return (NULL);
	return (dt);
}

int	start_sm(t_philo *rules, t_phildt *philos)
{
	int			i;
	pthread_t	monitor;

	rules->start_ms = get_time_ms();
	rules->stop = 0;
	i = -1;
	while (++i < rules->n_phil)
	{
		if (pthread_create(&philos[i].thread, NULL,
				philo_routine, &philos[i]) != 0)
		{
			while (--i >= 0)
				pthread_join(philos[i].thread, NULL);
			return (1);
		}
	}
	if (launch_monitor(philos, &monitor) != 0)
		return (1);
	i = 0;
	while (i < rules->n_phil)
		pthread_join(philos[i++].thread, NULL);
	pthread_join(monitor, NULL);
	return (0);
}

int	main(int ac, char **av)
{
	t_philo		st;
	t_phildt	*philos;
	int			i;
	int			status;

	status = 0;
	pars(ac, av, &st, &status);
	if (status == -2)
		return (1);
	philos = set_phils(&st);
	if (!philos)
	{
		wr_exit(&status, "malloc failed\n");
		return (1);
	}
	i = 0;
	while (i < st.n_phil)
	{
		printf("Philo %d: id=%d, leftfork=%p, rightfork=%p, nphilEat=%d, lasteat=%lld\n",
			i, philos[i].id, (void *)philos[i].leftfork,
			(void *)philos[i].rightfork, philos[i].nphileat, philos[i].lasteat);
		i++;
	}
	printf("%d\n%d\n%d\n%d\n%d\n", st.n_phil,
		st.t_die, st.t_eat, st.t_slep, st.n_t_eat);
	if (start_sm(&st, philos) != 0)
	{
		free_all(philos, &st, philos[0].leftfork);
		return (1);
	}
	free_all(philos, &st, philos[0].leftfork);
}
