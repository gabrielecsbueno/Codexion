/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:46 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:22:11 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_one_dongle(t_table *table, int i);

int	init_mutexes(t_table *table)
{
	if (pthread_mutex_init(&table->stop_lock, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&table->log_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&table->stop_lock);
		return (-1);
	}
	if (pthread_mutex_init(&table->ready_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&table->stop_lock);
		pthread_mutex_destroy(&table->log_mutex);
		return (-1);
	}
	if (pthread_mutex_init(&table->seq_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&table->stop_lock);
		pthread_mutex_destroy(&table->log_mutex);
		pthread_mutex_destroy(&table->ready_lock);
		return (-1);
	}
	table->mutexes_ready = 1;
	return (0);
}

int	init_table(t_config *config, t_table *table)
{
	memset(table, 0, sizeof(t_table));
	table->config = config;
	table->start_time_ms = now_ms();
	if (init_mutexes(table) != 0)
		return (-1);
	if (init_coders(table) != 0)
		return (-1);
	if (init_dongles(table) != 0)
		return (-1);
	return (0);
}

int	init_coders(t_table *table)
{
	int		i;
	long	n;

	n = table->config->n_coders;
	table->coders = malloc(sizeof(t_coder) * n);
	if (!table->coders)
		return (-1);
	memset(table->coders, 0, sizeof(t_coder) * n);
	i = 0;
	while (i < n)
	{
		table->coders[i].id = i + 1;
		table->coders[i].left_dongle_id = i + 1;
		table->coders[i].right_dongle_id = ((i + 1) % n) + 1;
		table->coders[i].last_compile_start = table->start_time_ms;
		table->coders[i].table = table;
		if (pthread_mutex_init(&table->coders[i].lock, NULL) != 0)
			return (-1);
		table->coders_ready++;
		i++;
	}
	return (0);
}

int	init_dongles(t_table *table)
{
	int	i;

	table->dongles = malloc(sizeof(t_dongle) * table->config->n_coders);
	if (!table->dongles)
		return (-1);
	memset(table->dongles, 0, sizeof(t_dongle) * table->config->n_coders);
	i = 0;
	while (i < table->config->n_coders)
	{
		if (init_one_dongle(table, i) != 0)
			return (-1);
		i++;
	}
	return (0);
}

/* On failure each init only returns -1 and leaves the counters
(mutexes_ready, coders_ready, dongles_ready) describing what was set up.
The free_all in main is the single owner of the cleanup, called once. */
static int	init_one_dongle(t_table *table, int i)
{
	table->dongles[i].id = i + 1;
	table->dongles[i].owner_coder_id = -1;
	if (pthread_cond_init(&table->dongles[i].cond, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&table->dongles[i].lock, NULL) != 0)
	{
		pthread_cond_destroy(&table->dongles[i].cond);
		return (-1);
	}
	table->dongles_ready++;
	table->dongles[i].queue = heap_init(table);
	if (!table->dongles[i].queue)
		return (-1);
	return (0);
}
