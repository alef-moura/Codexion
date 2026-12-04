/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alesferr <alesferr@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:46:44 by alesferr          #+#    #+#             */
/*   Updated: 2026/12/04 17:46:48 by alesferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** O pedido "a" vem antes do "b"? Menor chave ganha. Se as chaves
** forem iguais (empate), vence o menor numero de coder: assim o
** resultado e sempre o mesmo (desempate deterministico).
*/
static int	heap_less(t_heap *heap, int a, int b)
{
	if (heap->data[a].key != heap->data[b].key)
		return (heap->data[a].key < heap->data[b].key);
	return (heap->data[a].id < heap->data[b].id);
}

/*
** Troca dois pedidos de lugar.
*/
static void	heap_swap(t_heap *heap, int a, int b)
{
	t_request	tmp;

	tmp = heap->data[a];
	heap->data[a] = heap->data[b];
	heap->data[b] = tmp;
}

/*
** Enquanto o pedido for melhor que o "pai", sobe uma posicao.
*/
void	sift_up(t_heap *heap, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!heap_less(heap, i, parent))
			return ;
		heap_swap(heap, i, parent);
		i = parent;
	}
}

/*
** Escolhe o melhor dos dois filhos de "i".
*/
static int	pick_child(t_heap *heap, int i)
{
	int	left;
	int	right;

	left = 2 * i + 1;
	right = left + 1;
	if (right < heap->size && heap_less(heap, right, left))
		return (right);
	return (left);
}

/*
** Enquanto algum filho for melhor que o pedido, desce uma posicao.
*/
void	sift_down(t_heap *heap, int i)
{
	int	child;

	while (2 * i + 1 < heap->size)
	{
		child = pick_child(heap, i);
		if (!heap_less(heap, child, i))
			return ;
		heap_swap(heap, child, i);
		i = child;
	}
}
