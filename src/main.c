/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 22:18:44 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 16:40:26 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	ft_strlen(const char *s)
{
	int	len;

	len = 0;
	if (!s)
		return (0);
	while (s[len])
		len++;
	return (len);
}

static	int	print_usage(void)
{
	const char	*u1 = "Usage: ./philo n_philo t_die t_eat t_sleep [must_eat]\n";

	write(2, u1, ft_strlen(u1));
	return (1);
}

int	main(int argc, char **argv)
{
	t_rules	rules;

	memset(&rules, 0, sizeof(rules));
	if (argc != 5 && argc != 6)
		return (print_usage());
	if (parse_args(argc, argv, &rules) != 0)
		return (1);
	if (init_all(&rules) != 0)
	{
		write(2, "init failed", 12);
		return (1);
	}
	if (start_simulation(&rules) != 0)
	{
		cleanup_all(&rules);
		write(2, "run failed", 11);
		return (1);
	}
	cleanup_all(&rules);
	return (0);
}
