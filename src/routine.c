/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:57:34 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 12:55:45 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void	do_eat(t_philo *p)
{
	lock_forks(p);
	pthread_mutex_lock(&p->meal_mtx);
	p->last_meal_ms = now_ms();
	p->meals++;
	pthread_mutex_unlock(&p->meal_mtx);
	print_state(p, "is eating\n");
	ft_usleep_stop(p->rules, p->rules->t_eat);
	unlock_forks(p);
}

static void	do_sleep(t_philo *p)
{
	print_state(p, "is sleeping\n");
	ft_usleep_stop(p->rules, p->rules->t_sleep);
}

static void	do_think(t_philo *p)
{
	print_state(p, "is thinking\n");
}

static void	*thread_main(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	if (p->rules->n_philo == 1)
	{
		run_single(p);
		return (0);
	}
	if (p->id % 2 == 0)
		usleep(1000);
	while (!get_stop(p->rules))
	{
		do_eat(p);
		do_sleep(p);
		do_think(p);
	}
	return (0);
}

void	*philo_routine(void *arg)
{
	return (thread_main(arg));
}
