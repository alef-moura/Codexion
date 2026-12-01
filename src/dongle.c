/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Este dongle NAO esta pronto para o coder "id" se: ele nao e o
** primeiro da fila, ou o dongle esta em uso, ou ainda esta em cooldown.
*/
static int	not_ready(t_dongle *dongle, int id)
{
	if (heap_top_id(&dongle->queue) != id || dongle->in_use)
		return (1);
	return (now_ms() < dongle->free_at);
}

/*
** Tenta pegar os DOIS dongles de uma vez (tudo ou nada). Os mutexes
** sao trancados sempre na mesma ordem (menor numero primeiro): sem
** deadlock. Se nao der, "blocker" diz qual dongle esta atrapalhando.
*/
static int	try_take(t_coder *c, t_dongle **blocker)
{
	int	ok;

	pthread_mutex_lock(&c->first->mutex);
	pthread_mutex_lock(&c->second->mutex);
	ok = !not_ready(c->first, c->id) && !not_ready(c->second, c->id);
	if (ok)
	{
		heap_pop(&c->first->queue);
		heap_pop(&c->second->queue);
		c->first->in_use = 1;
		c->second->in_use = 1;
	}
	*blocker = c->first;
	if (!not_ready(c->first, c->id))
		*blocker = c->second;
	pthread_mutex_unlock(&c->second->mutex);
	pthread_mutex_unlock(&c->first->mutex);
	return (ok);
}

/*
** Espera um pouco (no maximo 1 ms) no dongle que atrapalha. Se alguem
** devolver o dongle, o broadcast acorda antes. O limite de 1 ms tambem
** cobre o fim do cooldown.
*/
static void	nap(t_dongle *dongle)
{
	struct timespec	ts;

	pthread_mutex_lock(&dongle->mutex);
	set_deadline(&ts, now_ms() + 1);
	pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
	pthread_mutex_unlock(&dongle->mutex);
}

/*
** Pega os dois dongles: entra na fila e tenta ate conseguir (ou ate a
** simulacao acabar). Devolve 1 se pegou os dois, 0 se a simulacao acabou.
*/
int	take_dongles(t_coder *coder)
{
	t_dongle	*blocker;

	if (!queue_up(coder))
		return (0);
	while (!is_stopped(coder->sim))
	{
		if (try_take(coder, &blocker))
		{
			log_state(coder, "has taken a dongle");
			log_state(coder, "has taken a dongle");
			return (1);
		}
		nap(blocker);
	}
	return (0);
}

/*
** Devolve o dongle a mesa. Ele fica indisponivel ate "free_at"
** (agora + cooldown). O broadcast acorda quem esta esperando.
*/
void	release_dongle(t_sim *sim, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = 0;
	dongle->free_at = now_ms() + sim->cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
