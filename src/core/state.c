/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:22:03 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:23:54 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	sim_is_over(t_table *table)
{
	int	value;

	pthread_mutex_lock(&table->stop_lock);
	value = table->simulation_over;
	pthread_mutex_unlock(&table->stop_lock);
	return (value);
}

void	set_sim_over(t_table *table, int value)
{
	pthread_mutex_lock(&table->stop_lock);
	table->simulation_over = value;
	pthread_mutex_unlock(&table->stop_lock);
}

int	get_ready(t_table *table)
{
	int	value;

	pthread_mutex_lock(&table->ready_lock);
	value = table->ready;
	pthread_mutex_unlock(&table->ready_lock);
	return (value);
}

void	set_ready(t_table *table, int value)
{
	pthread_mutex_lock(&table->ready_lock);
	table->ready = value;
	pthread_mutex_unlock(&table->ready_lock);
}

long long	next_seq(t_table *table)
{
	long long	value;

	pthread_mutex_lock(&table->seq_lock);
	table->seq++;
	value = table->seq;
	pthread_mutex_unlock(&table->seq_lock);
	return (value);
}
