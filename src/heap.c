/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by alesferr          #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Cria uma fila de prioridade (heap) vazia, com espaco para
** "capacity" pedidos.
*/
int	heap_init(t_heap *heap, int capacity)
{
	heap->data = malloc(sizeof(t_request) * capacity);
	if (heap->data == NULL)
		return (0);
	heap->size = 0;
	heap->capacity = capacity;
	return (1);
}

/*
** Coloca um pedido no final e o "sobe" ate a posicao certa.
*/
int	heap_push(t_heap *heap, long key, int id)
{
	if (heap->size >= heap->capacity)
		return (0);
	heap->data[heap->size].key = key;
	heap->data[heap->size].id = id;
	heap->size++;
	sift_up(heap, heap->size - 1);
	return (1);
}

/*
** Remove o pedido do topo (o de maior prioridade).
*/
void	heap_pop(t_heap *heap)
{
	if (heap->size == 0)
		return ;
	heap->size--;
	heap->data[0] = heap->data[heap->size];
	sift_down(heap, 0);
}

/*
** Diz qual coder esta no topo da fila (ou -1 se a fila esta vazia).
*/
int	heap_top_id(t_heap *heap)
{
	if (heap->size == 0)
		return (-1);
	return (heap->data[0].id);
}

/*
** Libera a memoria da fila.
*/
void	heap_free(t_heap *heap)
{
	free(heap->data);
	heap->data = NULL;
	heap->size = 0;
}
