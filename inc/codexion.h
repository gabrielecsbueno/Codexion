/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:22:20 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:20:03 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

/******************************************************************************/
/*																			  */
/*                                   LIBS                                     */
/*  																		  */
/******************************************************************************/

// FUNC: pthread_create, pthread_join, pthread_mutex_init, pthread_mutex_lock,
//       pthread_mutex_unlock, pthread_mutex_destroy, pthread_cond_init,
//       pthread_cond_wait, pthread_cond_timedwait, pthread_cond_broadcast,
//       pthread_cond_destroy */
# include <pthread.h>

// FUNC: gettimeofday
# include <sys/time.h>

// FUNC: write, usleep
# include <unistd.h>

// FUNC: malloc, free, atoi
# include <stdlib.h>

// FUNC: printf, fprintf
# include <stdio.h>

// FUNC: strcmp, strlen, memset
# include <string.h>

/******************************************************************************/
/* 																			  */
/* 								  STRUCTS                                     */
/* 																			  */
/******************************************************************************/

// -------------------------------- enums --------------------------------------
typedef enum e_state
{
	TAKE_A_DONGLE,
	COMPILING,
	DEBUGGING,
	REFACTORING,
	BURNED_OUT
}	t_state;

typedef enum e_scheduler_type
{
	SCHEDULER_FIFO,
	SCHEDULER_EDF
}	t_scheduler_type;

// --------------------------- priority queues ---------------------------------

typedef struct s_req
{
	int			coder_id;
	long long	seq; // arrival sequence number (FIFO)
	long long	deadline; // time of the burnout (EDF)
}	t_req;

typedef struct s_cmp
{
	t_scheduler_type	scheduler;
	const t_req			*a;
	const t_req			*b;

}	t_cmp;

typedef struct s_heap
{
	t_req	*reqs; // dynamic array of the pending requests
	int		size; // how many coders are currently requesting
	int		capacity; // maximum size of the array
	t_cmp	cmp;
}	t_heap;

// ----------------------------- threads ---------------------------------------
typedef struct s_table	t_table;
typedef struct s_coder
{
	int				id;
	t_state			action;
	int				left_dongle_id;
	int				right_dongle_id;
	int				compiles_done;
	long long		last_compile_start;
	pthread_t		thread;
	pthread_mutex_t	lock;
	t_table			*table;
}	t_coder;

// ----------------------------- resources -------------------------------------

typedef struct s_dongle
{
	int				id; // 1 -> n_coders
	int				owner_coder_id; // coder holding it, -1 when it is free
	long long		free_at_ms; // when the cooldown ends, now + cooldown
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	t_heap			*queue; // heap
}	t_dongle;

// ---------------------------- global -----------------------------------------
typedef struct s_config
{
	long				n_coders;
	long long			time_to_burnout;
	long long			time_to_compile;
	long long			time_to_debug;
	long long			time_to_refactor;
	long long			n_compiles_req;
	long long			dongle_cooldown;
	t_scheduler_type	scheduler;
}	t_config;

typedef struct s_table
{
	t_config		*config;
	int				ready;
	long long		seq;
	int				simulation_over; // global stop flag
	long long		start_time_ms; // when the simulation started
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	stop_lock;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	ready_lock;
	pthread_mutex_t	seq_lock;
	pthread_t		monitor;
	int				mutexes_ready;
	int				coders_ready;
	int				dongles_ready;
}	t_table;

/******************************************************************************/
/* 																			  */
/* 								  FUNCTIONS                                   */
/* 																			  */
/******************************************************************************/

// -------------------------------- core/ ----------------------------------- //
// --------------------------- core/coder_state.c ------------------------------
int				get_compiles_done(t_coder *coder);
void			add_compiles_done(t_coder *coder);
long long		get_last_compile_start(t_coder *coder);

// --------------------------- core/init.c -------------------------------------
int				init_table(t_config *config, t_table *table);
int				init_mutexes(t_table *table);
int				init_coders(t_table *table);
int				init_dongles(t_table *table);

// --------------------------- core/main.c -------------------------------------

// --------------------------- core/parse.c ------------------------------------
t_config		*parser_args(int argc, char **argv);
int				is_positive_number(char *s);
void			fill_config(char **args, t_config *data);

// --------------------------- core/state.c ------------------------------------
int				sim_is_over(t_table *table);
void			set_ready(t_table *table, int value);
int				get_ready(t_table *table);
void			set_sim_over(t_table *table, int value);
long long		next_seq(t_table *table);

// --------------------------- core/time_utils.c -------------------------------
void			real_sleep(long long time_ms, t_table *table);
long long		now_ms(void);
long long		get_elapsed_ms(long long start);
struct timespec	abs_timespec_from_ms(long long target_ms);

// ----------------------------- heap/ -------------------------------------- //
// --------------------------- heap/cmp.c --------------------------------------
int				pick_cmp(t_heap *heap);

// --------------------------- heap/heap_ops.c ---------------------------------
int				heap_push(t_heap *heap, t_coder *coder);
int				heap_pop(t_heap *heap);

// --------------------------- heap/heap_sift.c --------------------------------
void			heap_swap(t_heap *heap, int a, int b);
void			sift_up(t_heap *heap, int i);
void			sift_down(t_heap *heap, int i);
int				min_child(t_heap *heap, int i);

// --------------------------- heap/heap.c -------------------------------------
t_heap			*heap_init(t_table *table);
void			heap_destroy(t_heap *heap);
int				heap_size(t_heap *heap);
int				heap_top_id(t_heap *heap);
t_req			*heap_peek(t_heap *heap);

// ----------------------------- sync/ -------------------------------------- //
// --------------------------- sync/cleanup.c ----------------------------------
void			destroy_mutexes(t_table *table);
void			cleanup_partial(t_table *table);
void			destroy_coders(t_table *table);
void			destroy_dongles(t_table *table);
void			free_all(t_table *table);

// --------------------------- sync/dongle_ops.c -------------------------------
int				take_dongles(t_coder *coder);
void			drop_dongles(t_coder *coder);

// --------------------------- sync/dongle.c -----------------------------------
int				dongle_request(t_coder *coder, t_dongle *dongle);
int				dongle_acquire(t_coder *coder, t_dongle *dongle);
void			dongle_release(t_coder *coder, t_dongle *dongle);
void			wait_for_dongle(t_dongle *dongle, t_table *table);

// ----------------------------- threads/ ----------------------------------- //
// --------------------------- threads/log.c -----------------------------------
void			log_state(t_coder *coder, t_state state);

// --------------------------- threads/monitor.c -------------------------------
void			*monitor_routine(void *arg_table);

// --------------------------- threads/routine.c -------------------------------
void			*coder_routine(void *arg);

#endif