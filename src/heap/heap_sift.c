/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_sift.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:41 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/15 12:13:59 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	heap_swap(t_heap *heap, int a, int b)
{
	t_req	temp;

	temp = heap->reqs[a];
	heap->reqs[a] = heap->reqs[b];
	heap->reqs[b] = temp;
}

void	sift_up(t_heap *heap, int i)
{
	int	parent;

	if (i == 0)
		return ;
	parent = (i - 1) / 2;
	heap->cmp.a = &heap->reqs[parent];
	heap->cmp.b = &heap->reqs[i];
	if (pick_cmp(heap) > 0)
	{
		heap_swap(heap, parent, i);
		sift_up(heap, parent);
	}
}

void	sift_down(t_heap *heap, int i)
{
	int	smallest;

	smallest = min_child(heap, i);
	if (smallest != i)
	{
		heap_swap(heap, i, smallest);
		sift_down(heap, smallest);
	}
}

int	min_child(t_heap *heap, int i)
{
	int	left;
	int	right;
	int	smallest;

	left = 2 * i + 1;
	right = 2 * i + 2;
	smallest = i;
	if (left < heap->size)
	{
		heap->cmp.a = &heap->reqs[smallest];
		heap->cmp.b = &heap->reqs[left];
		if (pick_cmp(heap) > 0)
			smallest = left;
	}
	if (right < heap->size)
	{
		heap->cmp.a = &heap->reqs[smallest];
		heap->cmp.b = &heap->reqs[right];
		if (pick_cmp(heap) > 0)
			smallest = right;
	}
	return (smallest);
}
