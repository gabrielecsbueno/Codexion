/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:54 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:29:00 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	scan_coders(t_table *table);
static int	check_burnout(t_coder *coder);
static void	declare_burnout(t_coder *coder);
static int	check_all_done(t_table *table);

/* Main loop of the independent monitoring thread */
void	*monitor_routine(void *arg_table)
{
	t_table	*table;

	table = (t_table *)arg_table;
	while (!get_ready(table))
		usleep(50);
	while (!sim_is_over(table))
	{
		if (scan_coders(table))
			return (NULL);
		if (check_all_done(table))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}

/* Helper: walks the coder list and measures the time elapsed since the
start of the last compilation */
static int	scan_coders(t_table *table)
{
	int	i;
	int	n_compiles;

	i = 0;
	n_compiles = table->config->n_compiles_req;
	while (i < table->config->n_coders)
	{
		if (get_compiles_done(&table->coders[i]) < n_compiles
			&& check_burnout(&table->coders[i]))
			return (1);
		i++;
	}
	return (0);
}

/* Helper: checks whether the elapsed time is greater than the allowed
limit (time_to_burnout); if so, the monitor declares the burnout */
static int	check_burnout(t_coder *coder)
{
	long long	time_value;

	pthread_mutex_lock(&coder->lock);
	time_value = coder->last_compile_start;
	pthread_mutex_unlock(&coder->lock);
	if (now_ms() - time_value > coder->table->config->time_to_burnout)
	{
		declare_burnout(coder);
		return (1);
	}
	return (0);
}

/* Helper: flags the end of the simulation and prints the burnout */
static void	declare_burnout(t_coder *coder)
{
	int	i;

	i = 0;
	set_sim_over(coder->table, 1);
	log_state(coder, BURNED_OUT);
	while (i < coder->table->config->n_coders)
	{
		pthread_mutex_lock(&coder->table->dongles[i].lock);
		pthread_cond_broadcast(&coder->table->dongles[i].cond);
		pthread_mutex_unlock(&coder->table->dongles[i].lock);
		i++;
	}
}

/* Helper: checks whether every coder has reached N compilations */
static int	check_all_done(t_table *table)
{
	int	i;
	int	count;
	int	compiles_done;

	i = 0;
	count = 0;
	while (i < table->config->n_coders)
	{
		compiles_done = get_compiles_done(&table->coders[i]);
		if (compiles_done >= table->config->n_compiles_req)
			count++;
		i++;
	}
	if (count == table->config->n_coders)
	{
		set_sim_over(table, 1);
		return (1);
	}
	return (0);
}
