/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:36 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/20 10:58:50 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	can_take_dongle(t_coder *coder, t_dongle *dongle);

/* Step 1: register the request, pushing the t_req into the queue */
int	dongle_request(t_coder *coder, t_dongle *dongle)
{
	int	ret;

	pthread_mutex_lock(&dongle->lock);
	ret = heap_push(dongle->queue, coder);
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
	return (ret);
}

/* Step 2: safe acquisition, waiting inside the predicate loop */
int	dongle_acquire(t_coder *coder, t_dongle *dongle)
{
	struct timespec	timespec;

	pthread_mutex_lock(&dongle->lock);
	while (can_take_dongle(coder, dongle) == 0)
	{
		if (dongle->owner_coder_id == -1 && now_ms() < dongle->free_at_ms)
		{
			timespec = abs_timespec_from_ms(dongle->free_at_ms);
			pthread_cond_timedwait(
				&dongle->cond,
				&dongle->lock,
				&timespec
				);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->lock);
	}
	if (sim_is_over(coder->table))
		return (pthread_mutex_unlock(&dongle->lock), -1);
	heap_pop(dongle->queue);
	dongle->owner_coder_id = coder->id;
	pthread_mutex_unlock(&dongle->lock);
	return (0);
}

/* Helper: predicate, returns 1 if the dongle can be taken, 0 if not */
static int	can_take_dongle(t_coder *coder, t_dongle *dongle)
{
	if (sim_is_over(coder->table))
		return (1);
	if (dongle->owner_coder_id != -1)
		return (0);
	if (now_ms() < dongle->free_at_ms)
		return (0);
	if (heap_top_id(dongle->queue) != coder->id)
		return (0);
	return (1);
}

/* Step 3: release the dongle and start its cooldown */
void	dongle_release(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->owner_coder_id = -1;
	dongle->free_at_ms = now_ms() + coder->table->config->dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
}

/* Case n == 1: a single coder and a single dongle, so the second one
never exists */
void	wait_for_dongle(t_dongle *dongle, t_table *table)
{
	pthread_mutex_lock(&dongle->lock);
	while (!sim_is_over(table))
		pthread_cond_wait(&dongle->cond, &dongle->lock);
	pthread_mutex_unlock(&dongle->lock);
}
