/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:19 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:22:50 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Pipeline:
1. parse the arguments into the config struct
2. allocate the table
3. init_table
4. create every thread
5. store the simulation start time
6. open the start barrier (set_ready(table, 1))
7. join each coder thread
8. free everything
*/
static void	start_sim(t_table *table);

int	main(int argc, char **argv)
{
	t_config	*data_config;
	t_table		*table;

	data_config = parser_args(argc, argv);
	if (!data_config)
		return (write(2, "Error\n", 6), 1);
	table = malloc(sizeof(t_table));
	if (!table)
		return (write(2, "Error\n", 6), free(data_config), 1);
	if (init_table(data_config, table) != 0)
		return (write(2, "Error\n", 6), free_all(table), 1);
	start_sim(table);
	return (free_all(table), 0);
}

static void	start_sim(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->config->n_coders)
	{
		pthread_create(&table->coders[i].thread, NULL, coder_routine,
			&table->coders[i]);
		i++;
	}
	pthread_create(&table->monitor, NULL, monitor_routine, table);
	table->start_time_ms = now_ms();
	i = 0;
	while (i < table->config->n_coders)
	{
		pthread_mutex_lock(&table->coders[i].lock);
		table->coders[i].last_compile_start = table->start_time_ms;
		pthread_mutex_unlock(&table->coders[i].lock);
		i++;
	}
	set_ready(table, 1);
	i = 0;
	while (i < table->config->n_coders)
		pthread_join(table->coders[i++].thread, NULL);
	pthread_join(table->monitor, NULL);
}
