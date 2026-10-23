/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:22:06 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:24:08 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Time helper functions, all in milliseconds */
long long	now_ms(void)
{
	struct timeval	time;
	long long		ms;

	gettimeofday(&time, NULL);
	ms = (time.tv_sec * 1000LL) + (time.tv_usec / 1000);
	return (ms);
}

long long	get_elapsed_ms(long long start)
{
	long long	end;

	end = now_ms();
	return (end - start);
}

void	real_sleep(long long time_ms, t_table *table) // precise_sleep
{
	long long	start;

	start = now_ms();
	while ((now_ms() - start) < time_ms && !sim_is_over(table))
		usleep(200);
}

struct timespec	abs_timespec_from_ms(long long target_ms)
{
	struct timespec	time_nanosec;

	time_nanosec.tv_sec = target_ms / 1000;
	time_nanosec.tv_nsec = ((target_ms % 1000) * 1000000L);
	if (time_nanosec.tv_nsec >= 1000000000L)
	{
		time_nanosec.tv_sec += 1;
		time_nanosec.tv_nsec -= 1000000000L;
	}
	return (time_nanosec);
}

/*
usleep(200); // sleeps in small slices of 0.2 ms

int	main(void)  // test: build with cc src/core/time_utils.c -I inc
{
	long long	start;
	long long	time;

	start = now_ms();
	real_sleep(100);
	time = get_elapsed_ms(start);
	printf("%lld", time);
	return (0);
}
*/