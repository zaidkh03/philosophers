/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:45:07 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/18 10:13:29 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static long	rel_ms(t_rules *r)
{
	return (now_ms() - r->start_ms);
}

void	print_state(t_philo *p, const char *msg)
{
	if (!p || !msg)
		return ;
	pthread_mutex_lock(&p->rules->print_mtx);
	if (get_stop(p->rules))
	{
		pthread_mutex_unlock(&p->rules->print_mtx);
		return ;
	}
	printf("%ld %d %s", rel_ms(p->rules), p->id, msg);
	pthread_mutex_unlock(&p->rules->print_mtx);
}

void	print_death_and_stop(t_rules *r, int id)
{
	pthread_mutex_lock(&r->print_mtx);
	set_stop(r, 1);
	printf("%ld %d died\n", rel_ms(r), id);
	pthread_mutex_unlock(&r->print_mtx);
}
