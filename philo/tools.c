/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-ijj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 22:58:32 by mait-ijj          #+#    #+#             */
/*   Updated: 2025/08/29 22:58:35 by mait-ijj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t	ft_strlen(const char *s)
{
	size_t	length;

	length = 0;
	if (!s)
		return (0);
	while (s[length] != '\0')
	{
		length++;
	}
	return (length);
}

void	ft_isdigits(char *arg, int *status)
{
	int	i;

	i = 0;
	if (!arg && *status == 0)
	{
		wr_exit(status, "invalid arguments\n");
		return ;
	}
	if (arg[i] == '\0' && *status == 0)
	{
		wr_exit(status, "invalid argument\n");
		return ;
	}
	if (arg[i] == '-' || arg[i] == '+')
		i++;
	while (arg[i])
	{
		if ((arg[i] < '0' || arg[i] > '9') && *status == 0)
		{
			wr_exit(status, "invalid characters\n");
			return ;
		}
		i++;
	}
}

void	wr_exit(int *status, char *message)
{
	write(2, message, ft_strlen(message));
	*status = -2;
}

int	ft_atoi(const char *nptr, int *status)
{
	int		sign;
	long	r;

	r = 0;
	sign = 1;
	while (*nptr == 32 || (*nptr >= 9 && *nptr <= 13))
		nptr++;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign = -1;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		r = r * 10 + *nptr - '0';
		nptr++;
	}
	if (((sign * r) > 2147483647 || (sign * r) < -2147483648) && *status == 0)
	{
		wr_exit(status, "number too long\n");
		return (-1);
	}
	return (sign * r);
}

void	init_struct(int *ar, t_philo *st)
{
	if (ar)
	{
		st->n_phil = ar[0];
		st->t_die = ar[1];
		st->t_eat = ar[2];
		st->t_slep = ar[3];
		st->n_t_eat = ar[4];
	}
}
