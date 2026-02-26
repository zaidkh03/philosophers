/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 22:22:30 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 12:58:36 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	is_digitstr(const char *s)
{
	int	i;

	if (!s || !*s)
		return (0);
	i = 0;
	if (s[i] == '+')
		i++;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	safe_atol_pos(const char *s, long *out)
{
	long	acc;
	int		i;

	if (!is_digitstr(s))
		return (1);
	acc = 0;
	i = 0;
	if (s[i] == '+')
		i++;
	while (s[i])
	{
		if (acc > (LONG_MAX - (s[i] - '0')) / 10)
			return (1);
		acc = acc * 10 + (s[i] - '0');
		i++;
	}
	*out = acc;
	return (0);
}

int	safe_atoi_pos(const char *s, int *out)
{
	long	val;

	if (safe_atol_pos(s, &val) != 0)
		return (1);
	if (val > INT_MAX)
		return (1);
	*out = (int)val;
	return (0);
}

int	get_stop(t_rules *r)
{
	int	v;

	pthread_mutex_lock(&r->stop_mtx);
	v = r->stop;
	pthread_mutex_unlock(&r->stop_mtx);
	return (v);
}

void	set_stop(t_rules *r, int v)
{
	pthread_mutex_lock(&r->stop_mtx);
	r->stop = v;
	pthread_mutex_unlock(&r->stop_mtx);
}
