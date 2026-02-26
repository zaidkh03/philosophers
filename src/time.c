/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 22:22:01 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 12:58:05 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long	now_ms(void)
{
	struct timeval	v;

	gettimeofday(&v, 0);
	return ((v.tv_sec * 1000L) + (v.tv_usec / 1000L));
}

void	ft_usleep(long ms)
{
	long	start;

	start = now_ms();
	while (now_ms() - start < ms)
		usleep(200);
}

void	ft_usleep_stop(t_rules *r, long ms)
{
	long	start;

	start = now_ms();
	while (!get_stop(r) && (now_ms() - start < ms))
		usleep(200);
}

void	run_single(t_philo *p)
{
	pthread_mutex_lock(&p->rules->forks[p->left]);
	print_state(p, "has taken a fork\n");
	ft_usleep_stop(p->rules, p->rules->t_die + 1);
	pthread_mutex_unlock(&p->rules->forks[p->left]);
}
