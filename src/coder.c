/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/12/01 18:32:48 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

/*
** Compila: anota o inicio (reinicia o relogio do burnout), espera o
** tempo de compilacao, conta +1 compilacao e devolve os dongles.
*/
static void	compile(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&coder->lock);
	coder->last_start = now_ms();
	pthread_mutex_unlock(&coder->lock);
	log_state(coder, "is compiling");
	smart_sleep(sim, sim->compile);
	pthread_mutex_lock(&coder->lock);
	coder->compiles++;
	pthread_mutex_unlock(&coder->lock);
	release_dongle(sim, coder->second);
	release_dongle(sim, coder->first);
}

/*
** Depois de compilar: debugar e refatorar.
*/
static void	rest(t_coder *coder)
{
	log_state(coder, "is debugging");
	smart_sleep(coder->sim, coder->sim->debug);
	log_state(coder, "is refactoring");
	smart_sleep(coder->sim, coder->sim->refactor);
}

/*
** Caso especial: 1 coder = 1 dongle. Ele pega o unico dongle, nunca
** consegue o segundo e fica esperando o burnout.
*/
static void	*lonely_coder(t_coder *coder)
{
	pthread_mutex_lock(&coder->first->mutex);
	coder->first->in_use = 1;
	pthread_mutex_unlock(&coder->first->mutex);
	log_state(coder, "has taken a dongle");
	while (!is_stopped(coder->sim))
		usleep(500);
	return (NULL);
}

/*
** Vida de cada coder (uma thread por coder): pega dongles, compila,
** debuga, refatora... ate a simulacao acabar ou ele compilar o bastante.
** Os coders pares esperam 2 ms no inicio: assim os impares pedem
** primeiro e dois vizinhos nao disputam os mesmos dongles ao mesmo tempo.
*/
void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->sim->n == 1)
		return (lonely_coder(coder));
	if (coder->id % 2 == 0)
		usleep(2000);
	while (get_compiles(coder) < coder->sim->required)
	{
		if (is_stopped(coder->sim) || !take_dongles(coder))
			break ;
		compile(coder);
		rest(coder);
	}
	return (NULL);
}
