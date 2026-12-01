/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Converte texto em numero. So aceita digitos (sem sinal, sem letras,
** sem espaco) e valores que cabem em um int.
*/
static int	parse_number(char *str, long *out)
{
	long	value;
	int		i;

	if (str[0] == '\0')
		return (0);
	value = 0;
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		value = value * 10 + (str[i] - '0');
		if (value > 2147483647L)
			return (0);
		i++;
	}
	*out = value;
	return (1);
}

/*
** Le os 7 numeros (argv[1] ate argv[7]) para o vetor "nums".
*/
static int	read_numbers(char **argv, long *nums)
{
	int	i;

	i = 0;
	while (i < 7)
	{
		if (!parse_number(argv[i + 1], &nums[i]))
			return (0);
		i++;
	}
	return (1);
}

/*
** O agendador precisa ser exatamente "fifo" ou "edf".
*/
static int	read_scheduler(char *str, t_sim *sim)
{
	if (strcmp(str, "fifo") == 0)
		sim->use_edf = 0;
	else if (strcmp(str, "edf") == 0)
		sim->use_edf = 1;
	else
		return (0);
	return (1);
}

/*
** Valida e guarda os argumentos dentro da struct "sim".
** Devolve 1 se esta tudo certo e 0 se algo for invalido.
*/
int	parse_args(int argc, char **argv, t_sim *sim)
{
	long	nums[7];

	if (argc != 9 || !read_numbers(argv, nums))
		return (0);
	if (nums[0] < 1 || nums[1] < 1 || nums[2] < 1 || nums[5] < 1)
		return (0);
	sim->n = (int)nums[0];
	sim->burnout = nums[1];
	sim->compile = nums[2];
	sim->debug = nums[3];
	sim->refactor = nums[4];
	sim->required = (int)nums[5];
	sim->cooldown = nums[6];
	return (read_scheduler(argv[8], sim));
}
