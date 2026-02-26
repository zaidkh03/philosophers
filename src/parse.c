/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 22:20:31 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/18 10:13:24 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	parse_one(const char *s, long *dst)
{
	if (!s || !*s)
		return (1);
	if (safe_atol_pos(s, dst) != 0)
		return (1);
	return (0);
}

static int	validate_rules(t_rules *r)
{
	if (r->n_philo <= 0)
		return (1);
	if (r->t_die < 0 || r->t_eat < 0 || r->t_sleep < 0)
		return (1);
	if (r->must_eat == 0)
		return (1);
	return (0);
}

int	parse_args(int argc, char **argv, t_rules *r)
{
	long	val;

	if (parse_one(argv[1], &val))
		return (write(2, "bad n_philo\n", 12), 1);
	r->n_philo = (int)val;
	if (parse_one(argv[2], &r->t_die))
		return (write(2, "bad t_die\n", 10), 1);
	if (parse_one(argv[3], &r->t_eat))
		return (write(2, "bad t_eat\n", 10), 1);
	if (parse_one(argv[4], &r->t_sleep))
		return (write(2, "bad t_sleep\n", 12), 1);
	r->must_eat = -1;
	if (argc == 6)
	{
		if (parse_one(argv[5], &val))
			return (write(2, "bad must_eat\n", 13), 1);
		r->must_eat = (int)val;
	}
	if (validate_rules(r))
		return (write(2, "invalid args\n", 13), 1);
	return (0);
}
