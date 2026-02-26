/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:57:01 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/18 10:13:04 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void	lock_left(t_philo *p)
{
	pthread_mutex_lock(&p->rules->forks[p->left]);
	print_state(p, "has taken a fork\n");
}

static void	lock_right(t_philo *p)
{
	pthread_mutex_lock(&p->rules->forks[p->right]);
	print_state(p, "has taken a fork\n");
}

void	lock_forks(t_philo *p)
{
	if (p->id % 2 == 1)
	{
		lock_left(p);
		lock_right(p);
	}
	else
	{
		lock_right(p);
		lock_left(p);
	}
}

void	unlock_forks(t_philo *p)
{
	pthread_mutex_unlock(&p->rules->forks[p->left]);
	pthread_mutex_unlock(&p->rules->forks[p->right]);
}
