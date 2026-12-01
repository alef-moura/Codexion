/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Pergunta: "a simulacao ja acabou?". O flag "stop" tem seu proprio
** mutex para duas threads nunca mexerem nele ao mesmo tempo.
*/
int	is_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->stop_mutex);
	stopped = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stopped);
}

/*
** Liga o flag "stop" (a simulacao acabou).
*/
void	set_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
}

/*
** Escreve uma mensagem de estado. O log_mutex garante que duas threads
** nunca escrevem ao mesmo tempo (linhas nao se misturam). Depois do fim
** da simulacao nada mais e impresso, entao "burned out" fica por ultimo.
*/
void	log_state(t_coder *coder, char *msg)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim))
		printf("%ld %d %s\n", now_ms() - sim->start, coder->id, msg);
	pthread_mutex_unlock(&sim->log_mutex);
}
