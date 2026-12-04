/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/12/04 17:46:29 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Le (com mutex) o instante em que o coder comecou a ultima compilacao.
*/
long	get_last_start(t_coder *coder)
{
	long	value;

	pthread_mutex_lock(&coder->lock);
	value = coder->last_start;
	pthread_mutex_unlock(&coder->lock);
	return (value);
}

/*
** Le (com mutex) quantas vezes o coder ja compilou.
*/
int	get_compiles(t_coder *coder)
{
	int	value;

	pthread_mutex_lock(&coder->lock);
	value = coder->compiles;
	pthread_mutex_unlock(&coder->lock);
	return (value);
}
