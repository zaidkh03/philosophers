/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 08:13:18 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/18 10:21:34 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	spawn_philos(t_rules *r)
{
	int	i;

	i = 0;
	while (i < r->n_philo)
	{
		if (pthread_create(&r->philos[i].thread, 0,
				philo_routine, &r->philos[i]) != 0)
			return (1);
		i++;
	}
	return (0);
}

static void	join_philos(t_rules *r)
{
	int	i;

	i = 0;
	while (i < r->n_philo)
	{
		pthread_join(r->philos[i].thread, 0);
		i++;
	}
}

int	start_simulation(t_rules *r)
{
	pthread_t	mon;
	int			i;

	r->start_ms = now_ms();
	i = 0;
	while (i < r->n_philo)
	{
		pthread_mutex_lock(&r->philos[i].meal_mtx);
		r->philos[i].last_meal_ms = r->start_ms;
		pthread_mutex_unlock(&r->philos[i].meal_mtx);
		++i;
	}
	if (spawn_philos(r) != 0)
		return (1);
	if (pthread_create(&mon, 0, monitor_routine, r) != 0)
		return (1);
	pthread_join(mon, 0);
	set_stop(r, 1);
	join_philos(r);
	return (0);
}
