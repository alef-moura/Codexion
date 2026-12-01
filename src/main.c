/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Mostra como usar o programa quando os argumentos estao errados.
*/
static void	print_usage(void)
{
	fprintf(stderr, "Usage: ./codexion number_of_coders time_to_burnout ");
	fprintf(stderr, "time_to_compile time_to_debug time_to_refactor ");
	fprintf(stderr, "number_of_compiles_required dongle_cooldown ");
	fprintf(stderr, "scheduler\n");
	fprintf(stderr, "Numbers must be integers (>= 0). coders, burnout, ");
	fprintf(stderr, "compile and compiles_required must be >= 1.\n");
	fprintf(stderr, "scheduler must be exactly: fifo or edf\n");
}

/*
** Passos: 1) le os argumentos  2) prepara tudo  3) roda a simulacao
** 4) limpa a memoria. Nenhuma variavel global: tudo vive em "sim".
*/
int	main(int argc, char **argv)
{
	t_sim	sim;
	int		ok;

	memset(&sim, 0, sizeof(t_sim));
	if (!parse_args(argc, argv, &sim))
	{
		print_usage();
		return (1);
	}
	ok = init_sim(&sim);
	if (ok)
		ok = run_simulation(&sim);
	destroy_sim(&sim);
	if (!ok)
	{
		fprintf(stderr, "Error: could not run the simulation\n");
		return (1);
	}
	return (0);
}
