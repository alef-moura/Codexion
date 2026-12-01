/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Prepara UM dongle: mutex, variavel de condicao e fila (heap).
** A fila precisa de espaco para 2 pedidos (os 2 vizinhos do dongle).
*/
static int	init_one_dongle(t_dongle *dongle)
{
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (0);
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->mutex);
		return (0);
	}
	if (!heap_init(&dongle->queue, 2))
	{
		pthread_cond_destroy(&dongle->cond);
		pthread_mutex_destroy(&dongle->mutex);
		return (0);
	}
	dongle->in_use = 0;
	dongle->free_at = 0;
	return (1);
}

/*
** Cria os N dongles (1 dongle por coder).
*/
static int	init_dongles(t_sim *sim)
{
	sim->dongles = malloc(sizeof(t_dongle) * sim->n);
	if (sim->dongles == NULL)
		return (0);
	while (sim->dongles_ok < sim->n)
	{
		if (!init_one_dongle(&sim->dongles[sim->dongles_ok]))
			return (0);
		sim->dongles_ok++;
	}
	return (1);
}

/*
** Prepara UM coder. O coder "i" senta entre o dongle i (esquerda) e o
** dongle i+1 (direita). "first" e sempre o de menor numero.
*/
static int	init_coder(t_sim *sim, int i)
{
	t_coder	*coder;
	int		left;
	int		right;

	coder = &sim->coders[i];
	if (pthread_mutex_init(&coder->lock, NULL) != 0)
		return (0);
	left = i;
	right = (i + 1) % sim->n;
	coder->id = i + 1;
	coder->sim = sim;
	coder->first = &sim->dongles[left];
	coder->second = &sim->dongles[right];
	if (left > right)
	{
		coder->first = &sim->dongles[right];
		coder->second = &sim->dongles[left];
	}
	coder->last_start = sim->start;
	coder->compiles = 0;
	return (1);
}

/*
** Cria os N coders.
*/
static int	init_coders(t_sim *sim)
{
	sim->coders = malloc(sizeof(t_coder) * sim->n);
	if (sim->coders == NULL)
		return (0);
	while (sim->coders_ok < sim->n)
	{
		if (!init_coder(sim, sim->coders_ok))
			return (0);
		sim->coders_ok++;
	}
	return (1);
}

/*
** Prepara a simulacao inteira: relogio, mutexes de log/stop/ticket,
** dongles e coders.
*/
int	init_sim(t_sim *sim)
{
	sim->start = now_ms();
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
		return (0);
	sim->mutexes_ok = 1;
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (0);
	sim->mutexes_ok = 2;
	if (pthread_mutex_init(&sim->ticket_mutex, NULL) != 0)
		return (0);
	sim->mutexes_ok = 3;
	if (!init_dongles(sim) || !init_coders(sim))
		return (0);
	return (1);
}
