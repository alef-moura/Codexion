/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Cria uma thread para cada coder.
*/
static int	launch_coders(t_sim *sim)
{
	t_coder	*coder;

	while (sim->started < sim->n)
	{
		coder = &sim->coders[sim->started];
		if (pthread_create(&coder->thread, NULL, coder_routine, coder) != 0)
			return (0);
		sim->started++;
	}
	return (1);
}

/*
** Espera todas as threads de coders terminarem.
*/
static void	join_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->started)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

/*
** Roda tudo: cria os coders, cria o monitor e espera todos terminarem.
** Se algo falhar ao criar threads, manda parar e junta quem existe.
*/
int	run_simulation(t_sim *sim)
{
	int	ok;

	ok = launch_coders(sim);
	if (ok && pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
		ok = 0;
	if (!ok)
		stop_simulation(sim);
	else
		pthread_join(sim->monitor, NULL);
	join_coders(sim);
	return (ok);
}
