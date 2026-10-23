/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:22:00 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:30:15 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	wait_start(t_table *table);
static void	run_compile(t_coder *coder);
static void	run_debug(t_coder *coder);
static void	run_refactor(t_coder *coder);

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	wait_start(coder->table);
	if (coder->id % 2 == 0)
		usleep(10000);
	while (!sim_is_over(coder->table)
		&& get_compiles_done(coder) < coder->table->config->n_compiles_req
	)
	{
		run_compile(coder);
		run_debug(coder);
		run_refactor(coder);
		add_compiles_done(coder);
	}
	return (NULL);
}

static void	wait_start(t_table *table)
{
	while (!get_ready(table))
		usleep(50);
}

static void	run_compile(t_coder *coder)
{
	if (take_dongles(coder) != 0)
		return ;
	pthread_mutex_lock(&coder->lock);
	coder->last_compile_start = now_ms();
	pthread_mutex_unlock(&coder->lock);
	log_state(coder, COMPILING);
	real_sleep(coder->table->config->time_to_compile, coder->table);
	drop_dongles(coder);
}

static void	run_debug(t_coder *coder)
{
	log_state(coder, DEBUGGING);
	real_sleep(coder->table->config->time_to_debug, coder->table);
}

static void	run_refactor(t_coder *coder)
{
	log_state(coder, REFACTORING);
	real_sleep(coder->table->config->time_to_refactor, coder->table);
}
