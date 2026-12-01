/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Hora atual em milissegundos (relogio do sistema).
*/
long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

/*
** Dorme "ms" milissegundos, mas em pedacinhos de 0,5 ms para poder
** acordar na hora se a simulacao acabar (sem esperar o tempo todo).
*/
void	smart_sleep(t_sim *sim, long ms)
{
	long	end;

	end = now_ms() + ms;
	while (now_ms() < end && !is_stopped(sim))
		usleep(500);
}

/*
** Transforma um horario em ms no formato "timespec" que o
** pthread_cond_timedwait exige.
*/
void	set_deadline(struct timespec *ts, long when_ms)
{
	ts->tv_sec = when_ms / 1000;
	ts->tv_nsec = (when_ms % 1000) * 1000000L;
}
