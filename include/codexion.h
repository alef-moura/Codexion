/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>

# define ALIVE 0
# define DONE 1
# define BURNED 2

typedef struct s_request
{
	long	key;
	int		id;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	int			size;
	int			capacity;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_heap			queue;
	int				in_use;
	long			free_at;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	int				compiles;
	long			last_start;
	t_dongle		*first;
	t_dongle		*second;
	pthread_t		thread;
	pthread_mutex_t	lock;
	struct s_sim	*sim;
}	t_coder;

typedef struct s_sim
{
	int				n;
	int				required;
	int				use_edf;
	int				stop;
	long			burnout;
	long			compile;
	long			debug;
	long			refactor;
	long			cooldown;
	long			start;
	int				mutexes_ok;
	int				dongles_ok;
	int				coders_ok;
	int				started;
	long			next_ticket;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	ticket_mutex;
	pthread_t		monitor;
	t_dongle		*dongles;
	t_coder			*coders;
}	t_sim;

int		parse_args(int argc, char **argv, t_sim *sim);
int		init_sim(t_sim *sim);
void	destroy_sim(t_sim *sim);
int		run_simulation(t_sim *sim);
long	now_ms(void);
void	smart_sleep(t_sim *sim, long ms);
void	set_deadline(struct timespec *ts, long when_ms);
int		is_stopped(t_sim *sim);
void	set_stop(t_sim *sim);
void	log_state(t_coder *coder, char *msg);
void	wake_all(t_sim *sim);
void	announce_burnout(t_sim *sim, int id);
void	stop_simulation(t_sim *sim);
int		heap_init(t_heap *heap, int capacity);
int		heap_push(t_heap *heap, long key, int id);
void	heap_pop(t_heap *heap);
int		heap_top_id(t_heap *heap);
void	heap_free(t_heap *heap);
void	sift_up(t_heap *heap, int i);
void	sift_down(t_heap *heap, int i);
int		queue_up(t_coder *coder);
long	get_last_start(t_coder *coder);
int		get_compiles(t_coder *coder);
int		take_dongles(t_coder *coder);
void	release_dongle(t_sim *sim, t_dongle *dongle);
void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);

#endif
