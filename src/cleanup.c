/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:45:36 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 13:03:24 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void	cleanup_philos(t_rules *r)
{
	int	i;

	if (r->philos)
	{
		i = 0;
		while (i < r->n_philo)
		{
			pthread_mutex_destroy(&r->philos[i].meal_mtx);
			i++;
		}
		free(r->philos);
		r->philos = 0;
	}
}

static void	cleanup_forks_and_mutexes(t_rules *r)
{
	int	i;

	if (r->forks)
	{
		i = 0;
		while (i < r->n_philo)
		{
			pthread_mutex_destroy(&r->forks[i]);
			i++;
		}
		free(r->forks);
		r->forks = 0;
	}
	pthread_mutex_destroy(&r->print_mtx);
	pthread_mutex_destroy(&r->stop_mtx);
}

void	cleanup_all(t_rules *r)
{
	if (!r)
		return ;
	cleanup_philos(r);
	cleanup_forks_and_mutexes(r);
}
