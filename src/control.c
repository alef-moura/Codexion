/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Acorda todo mundo que esta esperando em algum dongle. Usado quando a
** simulacao acaba, para ninguem ficar travado em pthread_cond_wait.
*/
void	wake_all(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->n)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

/*
** Imprime "burned out" e encerra. Imprimir e ligar o flag acontecem
** juntos (dentro do log_mutex), entao nenhuma outra linha aparece depois.
*/
void	announce_burnout(t_sim *sim, int id)
{
	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim))
		printf("%ld %d burned out\n", now_ms() - sim->start, id);
	set_stop(sim);
	pthread_mutex_unlock(&sim->log_mutex);
	wake_all(sim);
}

/*
** Encerra a simulacao em silencio (todos compilaram o suficiente).
*/
void	stop_simulation(t_sim *sim)
{
	pthread_mutex_lock(&sim->log_mutex);
	set_stop(sim);
	pthread_mutex_unlock(&sim->log_mutex);
	wake_all(sim);
}
