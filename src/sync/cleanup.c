/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:31 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 00:29:32 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_mutexes(t_table *table)
{
	if (!table->mutexes_ready)
		return ;
	pthread_mutex_destroy(&table->log_mutex);
	pthread_mutex_destroy(&table->stop_lock);
	pthread_mutex_destroy(&table->ready_lock);
	pthread_mutex_destroy(&table->seq_lock);
}

void	destroy_coders(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->coders_ready)
		pthread_mutex_destroy(&table->coders[i++].lock);
	free(table->coders);
}

void	destroy_dongles(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->dongles_ready)
	{
		pthread_cond_destroy(&table->dongles[i].cond);
		pthread_mutex_destroy(&table->dongles[i].lock);
		heap_destroy(table->dongles[i].queue);
		i++;
	}
	free(table->dongles);
}

void	cleanup_partial(t_table *table)
{
	destroy_mutexes(table);
	destroy_coders(table);
	destroy_dongles(table);
}

void	free_all(t_table *table)
{
	cleanup_partial(table);
	free(table->config);
	free(table);
}
