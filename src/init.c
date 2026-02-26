/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:44:31 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 12:52:35 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	init_mutexes(t_rules *r)
{
	int	i;

	if (pthread_mutex_init(&r->print_mtx, 0) != 0)
		return (1);
	if (pthread_mutex_init(&r->stop_mtx, 0) != 0)
		return (pthread_mutex_destroy(&r->print_mtx), 1);
	r->forks = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) * r->n_philo);
	if (!r->forks)
		return (pthread_mutex_destroy(&r->print_mtx),
			pthread_mutex_destroy(&r->stop_mtx), 1);
	i = 0;
	while (i < r->n_philo)
	{
		if (pthread_mutex_init(&r->forks[i], 0) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&r->forks[i]);
			free(r->forks);
			pthread_mutex_destroy(&r->print_mtx);
			pthread_mutex_destroy(&r->stop_mtx);
			return (1);
		}
		i++;
	}
	return (0);
}

static void	setup_philos(t_rules *r)
{
	int	i;

	i = 0;
	while (i < r->n_philo)
	{
		r->philos[i].id = i + 1;
		r->philos[i].left = i;
		r->philos[i].right = (i + 1) % r->n_philo;
		r->philos[i].meals = 0;
		r->philos[i].last_meal_ms = r->start_ms;
		pthread_mutex_init(&r->philos[i].meal_mtx, 0);
		r->philos[i].rules = r;
		i++;
	}
}

int	init_all(t_rules *r)
{
	int	i;

	r->philos = 0;
	r->forks = 0;
	r->stop = 0;
	r->start_ms = now_ms();
	if (init_mutexes(r) != 0)
		return (1);
	r->philos = (t_philo *)malloc(sizeof(t_philo) * r->n_philo);
	if (!r->philos)
	{
		i = r->n_philo;
		while (--i >= 0)
			pthread_mutex_destroy(&r->forks[i]);
		free(r->forks);
		pthread_mutex_destroy(&r->print_mtx);
		pthread_mutex_destroy(&r->stop_mtx);
		return (1);
	}
	setup_philos(r);
	return (0);
}
