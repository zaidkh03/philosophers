/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 22:18:09 by zalkhali          #+#    #+#             */
/*   Updated: 2025/08/20 12:56:22 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_rules	t_rules;

typedef struct s_philo
{
	int					id;
	int					left;
	int					right;
	int					meals;
	long				last_meal_ms;
	pthread_t			thread;
	pthread_mutex_t		meal_mtx;
	t_rules				*rules;
}						t_philo;

struct					s_rules
{
	int					n_philo;
	long				t_die;
	long				t_eat;
	long				t_sleep;
	int					must_eat;
	long				start_ms;
	int					stop;
	pthread_mutex_t		*forks;
	pthread_mutex_t		print_mtx;
	pthread_mutex_t		stop_mtx;
	t_philo				*philos;
};

long					now_ms(void);
void					ft_usleep(long ms);
void					ft_usleep_stop(t_rules *r, long ms);

int						parse_args(int argc, char **argv, t_rules *r);

int						safe_atoi_pos(const char *s, int *out);
int						safe_atol_pos(const char *s, long *out);
int						is_digitstr(const char *s);
int						get_stop(t_rules *r);
void					set_stop(t_rules *r, int v);

int						init_all(t_rules *r);

void					cleanup_all(t_rules *r);

void					print_state(t_philo *p, const char *msg);
void					print_death_and_stop(t_rules *r, int id);

void					*philo_routine(void *arg);

void					lock_forks(t_philo *p);
void					unlock_forks(t_philo *p);

void					*monitor_routine(void *arg);

int						start_simulation(t_rules *r);
void					run_single(t_philo *p);

#endif