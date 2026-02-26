/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:58:09 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 13:04:53 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	stopped(t_rules *r)
{
	int	val;

	pthread_mutex_lock(&r->stop_mtx);
	val = r->stop;
	pthread_mutex_unlock(&r->stop_mtx);
	return (val);
}

static void	set_stopp(t_rules *r)
{
	pthread_mutex_lock(&r->stop_mtx);
	r->stop = 1;
	pthread_mutex_unlock(&r->stop_mtx);
}

static int	check_death(t_rules *r)
{
	int		i;
	long	now;

	i = 0;
	while (i < r->n_philo)
	{
		pthread_mutex_lock(&r->philos[i].meal_mtx);
		now = now_ms();
		if ((now - r->philos[i].last_meal_ms) > r->t_die)
		{
			print_state(&r->philos[i], "died\n");
			pthread_mutex_unlock(&r->philos[i].meal_mtx);
			set_stopp(r);
			return (1);
		}
		pthread_mutex_unlock(&r->philos[i].meal_mtx);
		i++;
	}
	return (0);
}

static int	check_meals(t_rules *r)
{
	int	i;
	int	done;

	if (r->must_eat <= 0)
		return (0);
	done = 1;
	i = 0;
	while (i < r->n_philo)
	{
		pthread_mutex_lock(&r->philos[i].meal_mtx);
		if (r->philos[i].meals < r->must_eat)
			done = 0;
		pthread_mutex_unlock(&r->philos[i].meal_mtx);
		i++;
	}
	if (done)
	{
		set_stopp(r);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_rules	*r;

	r = (t_rules *)arg;
	while (!stopped(r))
	{
		if (check_death(r) || check_meals(r))
			return (0);
		usleep(1000);
	}
	return (0);
}
