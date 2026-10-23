/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmp.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:34 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/20 10:58:27 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	cmp_edf(const t_req *a, const t_req *b)
{
	if (a->deadline < b->deadline)
		return (-1);
	if (a->deadline > b->deadline)
		return (1);
	return (0);
}

static int	cmp_fifo(const t_req *a, const t_req *b)
{
	if (a->seq < b->seq)
		return (-1);
	if (a->seq > b->seq)
		return (1);
	return (0);
}

static int	cmp_id_coder(const t_req *a, const t_req *b)
{
	if (a->coder_id < b->coder_id)
		return (-1);
	if (a->coder_id > b->coder_id)
		return (1);
	return (0);
}

// t_cmp must return < 0 when a has more priority than b, > 0 in the
// opposite case and 0 when they are equal

int	pick_cmp(t_heap *heap)
{
	int	cmp;

	if (heap->cmp.scheduler == SCHEDULER_FIFO)
		cmp = cmp_fifo(heap->cmp.a, heap->cmp.b);
	else
	{
		cmp = cmp_edf(heap->cmp.a, heap->cmp.b);
		if (cmp == 0)
			cmp = cmp_fifo(heap->cmp.a, heap->cmp.b);
	}
	if (cmp == 0)
		cmp = cmp_id_coder(heap->cmp.a, heap->cmp.b);
	return (cmp);
}
