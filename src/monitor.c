/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Olha um coder: ja compilou o bastante (DONE)? Estourou o prazo
** (BURNED)? Ou esta tudo bem (ALIVE)?
*/
static int	check_coder(t_sim *sim, t_coder *coder)
{
	if (get_compiles(coder) >= sim->required)
		return (DONE);
	if (now_ms() - get_last_start(coder) >= sim->burnout)
		return (BURNED);
	return (ALIVE);
}

/*
** Passa por todos os coders. Se algum estourou o prazo, anuncia o
** burnout. Se todos terminaram, encerra. Devolve 1 se a simulacao acabou.
*/
static int	scan_coders(t_sim *sim)
{
	int	i;
	int	state;
	int	done;

	i = 0;
	done = 0;
	while (i < sim->n)
	{
		state = check_coder(sim, &sim->coders[i]);
		if (state == BURNED)
		{
			announce_burnout(sim, sim->coders[i].id);
			return (1);
		}
		if (state == DONE)
			done++;
		i++;
	}
	if (done == sim->n)
		stop_simulation(sim);
	return (done == sim->n);
}

/*
** A thread "monitor": a cada 1 ms confere todos os coders. Assim o
** burnout e avisado com no maximo 	1 ms de atraso (limite: 10 ms).
*/
void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (!is_stopped(sim))
	{
		if (scan_coders(sim))
			break ;
		usleep(1000);
	}
	return (NULL);
}
