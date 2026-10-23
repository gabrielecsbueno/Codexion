/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:44 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/16 10:42:26 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_heap	*heap_init(t_table *table)
{
	t_heap	*heap;

	heap = malloc(sizeof(t_heap));
	if (!heap)
		return (NULL);
	heap->size = 0;
	heap->capacity = table->config->n_coders;
	heap->reqs = malloc(sizeof(t_req) * heap->capacity);
	if (!heap->reqs)
	{
		free(heap);
		return (NULL);
	}
	memset(heap->reqs, 0, sizeof(t_req) * heap->capacity);
	memset(&heap->cmp, 0, sizeof(t_cmp));
	heap->cmp.scheduler = table->config->scheduler;
	return (heap);
}

void	heap_destroy(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->reqs);
	free(heap);
}

int	heap_size(t_heap *heap)
{
	return (heap->size);
}

int	heap_top_id(t_heap *heap)
{
	if (!heap)
		return (-1);
	if (heap->size == 0)
		return (-1);
	return (heap->reqs[0].coder_id);
}

t_req	*heap_peek(t_heap *heap)
{
	if (!heap)
		return (NULL);
	if (heap->size == 0)
		return (NULL);
	return (&heap->reqs[0]);
}
