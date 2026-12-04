/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:47:09 by alesferr          #+#    #+#             */
/*   Updated: 2026/12/04 17:47:11 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Destroi os dongles (mutex, cond, fila) e libera o vetor.
*/
static void	destroy_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->dongles_ok)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		pthread_cond_destroy(&sim->dongles[i].cond);
		heap_free(&sim->dongles[i].queue);
		i++;
	}
	free(sim->dongles);
	sim->dongles = NULL;
}

/*
** Destroi os mutexes dos coders e libera o vetor.
*/
static void	destroy_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->coders_ok)
	{
		pthread_mutex_destroy(&sim->coders[i].lock);
		i++;
	}
	free(sim->coders);
	sim->coders = NULL;
}

/*
** Limpa tudo o que foi criado (so destroi o que realmente foi criado).
*/
void	destroy_sim(t_sim *sim)
{
	destroy_coders(sim);
	destroy_dongles(sim);
	if (sim->mutexes_ok >= 1)
		pthread_mutex_destroy(&sim->log_mutex);
	if (sim->mutexes_ok >= 2)
		pthread_mutex_destroy(&sim->stop_mutex);
	if (sim->mutexes_ok >= 3)
		pthread_mutex_destroy(&sim->ticket_mutex);
}
