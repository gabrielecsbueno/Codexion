/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_heap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 19:50:32 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/18 01:38:37 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// teste para o heap
// cc -Wall -Wextra -I inc test/test_heap.c $(find src/heap src/core src/sync -name '*.c' ! -name 'main.c')

#include "codexion.h"
#include <assert.h> // para apontar onde falhou

static t_table	*test_table(int n_coders)
{
	t_config	*config;
	t_table		*table;

	config = malloc(sizeof(t_config));
	config->n_coders = n_coders;
	table = malloc(sizeof(t_table));
	memset(table, 0, sizeof(t_table));
	table->config = config;
	pthread_mutex_init(&table->stop_lock, NULL);
	return (table);
}

static t_coder	*test_coder(t_table *table, int id, long long last_compile_start)
{
	t_coder	*coder;

	coder = malloc(sizeof(t_coder));
	coder->id = id;
	coder->last_compile_start = last_compile_start;
	coder->table = table;
	return (coder);
}

static void	test_fifo_order(void)
{
	t_table	*table;
	t_heap	*heap;
	t_coder	*c1;
	t_coder	*c2;
	t_coder	*c3;

	table = test_table(4);
	heap = heap_init(table);
	c1 = test_coder(table, 10, 0);
	c2 = test_coder(table, 20, 0);
	c3 = test_coder(table, 30, 0);
	heap_push(heap, c1, SCHEDULER_FIFO); // chega o 1
	heap_push(heap, c2, SCHEDULER_FIFO); // chega o 2
	heap_push(heap, c3, SCHEDULER_FIFO); // chega o 3
	assert(heap_top_id(heap) == 10); // quem chegou primeiro sai primeiro
	heap_pop(heap, SCHEDULER_FIFO);
	assert(heap_top_id(heap) == 20);
	heap_pop(heap, SCHEDULER_FIFO);
	assert(heap_top_id(heap) == 30);
	printf("test_fifo_order OK\n");
	heap_destroy(heap);
	destroy_dongles(table);
	destroy_coders(table);
	free(table->config);
	free(table);
}

static void	test_edf_order(void)
{
	t_table	*table;
	t_heap	*heap;
	t_coder	*c1;
	t_coder	*c2;
	t_coder	*c3;

	table = test_table(4);
	heap = heap_init(table);
	// deadline = last_compile_start + time_to_burnout (vem na config)
	table->config->time_to_burnout = 1000;
	c1 = test_coder(table, 10, 900); // deadine 1900 - mais longe
	c2 = test_coder(table, 20, 100); // deadine 1100 - mais proxima de chegar
	c3 = test_coder(table, 30, 500); // deadine 1500 - do meio
	heap_push(heap, c1, SCHEDULER_EDF); // chega o 1
	heap_push(heap, c2, SCHEDULER_EDF); // chega o 2
	heap_push(heap, c3, SCHEDULER_EDF); // chega o 3
	assert(heap_top_id(heap) == 20); // a mais proxima
	heap_pop(heap, SCHEDULER_EDF);
	assert(heap_top_id(heap) == 30);
	heap_pop(heap, SCHEDULER_EDF);
	assert(heap_top_id(heap) == 10);
	printf("test_edf_order OK\n");
	heap_destroy(heap);
	destroy_dongles(table);
	destroy_coders(table);
	free(table->config);
	free(table);
}

static void	test_pop_vazio(void)
{
	t_table	*table;
	t_heap	*heap;

	table = test_table(2);
	heap = heap_init(table);
	heap_pop(heap, SCHEDULER_FIFO); // nao pode crashar num heap vazio
	assert(heap_size(heap) == 0);
	assert(heap_top_id(heap) == -1);
	printf("test_pop_vazio OK\n");
	heap_destroy(heap);
	free(table->config);
	free(table);
}

int	main(void)
{
	test_fifo_order();
	test_edf_order();
	test_pop_vazio();
	printf("TODOS OS TESTES OK\n");
	return (0);
}
