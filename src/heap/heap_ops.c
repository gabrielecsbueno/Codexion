/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:39 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:25:22 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_push(t_heap *heap, t_coder *coder)
{
	int			i;
	long long	burnout;

	if (heap->size >= heap->capacity)
		return (-1);
	i = 0;
	while (i < heap->size)
	{
		if (heap->reqs[i].coder_id == coder->id)
			return (-1);
		i++;
	}
	burnout = coder->table->config->time_to_burnout;
	heap->reqs[heap->size].coder_id = coder->id;
	heap->reqs[heap->size].seq = next_seq(coder->table);
	heap->reqs[heap->size].deadline = (get_last_compile_start(coder) + burnout);
	heap->size++;
	sift_up(heap, heap->size - 1);
	return (0);
}

int	heap_pop(t_heap *heap)
{
	if (heap->size == 0)
		return (-1);
	heap->reqs[0] = heap->reqs[heap->size - 1];
	heap->size = heap->size - 1;
	sift_down(heap, 0);
	return (0);
}
