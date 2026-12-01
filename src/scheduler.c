/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Calcula a "chave" do pedido de um coder. MENOR chave = atendido antes.
** fifo: numero de chegada (ticket global: quem pediu primeiro ganha).
** edf: o prazo do coder (last_compile_start + time_to_burnout).
** A chave e a MESMA nos dois dongles do coder: isso evita que dois
** coders se bloqueiem em circulo (deadlock).
** Para virar LIFO: troque "ticket = sim->next_ticket;" por
** "ticket = -sim->next_ticket;" (o ultimo a chegar passa a ser o primeiro).
*/
static long	request_key(t_sim *sim, t_coder *coder)
{
	long	ticket;

	if (sim->use_edf)
		return (get_last_start(coder) + sim->burnout);
	pthread_mutex_lock(&sim->ticket_mutex);
	sim->next_ticket++;
	ticket = sim->next_ticket;
	pthread_mutex_unlock(&sim->ticket_mutex);
	return (ticket);
}

/*
** Entra na fila dos DOIS dongles ao mesmo tempo (mesma chave).
*/
int	queue_up(t_coder *coder)
{
	long	key;
	int		ok;

	key = request_key(coder->sim, coder);
	pthread_mutex_lock(&coder->first->mutex);
	ok = heap_push(&coder->first->queue, key, coder->id);
	pthread_mutex_unlock(&coder->first->mutex);
	pthread_mutex_lock(&coder->second->mutex);
	ok = ok && heap_push(&coder->second->queue, key, coder->id);
	pthread_mutex_unlock(&coder->second->mutex);
	return (ok);
}
