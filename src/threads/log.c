/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:48 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/12 14:50:55 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static const char	*state_to_str(int n_state)
{
	if (n_state == 0)
		return ("has taken a dongle");
	if (n_state == 1)
		return ("is compiling");
	if (n_state == 2)
		return ("is debugging");
	if (n_state == 3)
		return ("is refactoring");
	if (n_state == 4)
		return ("burned out");
	return ("Error");
}

void	log_state(t_coder *coder, t_state state)
{
	long long	time;

	pthread_mutex_lock(&coder->table->log_mutex);
	time = get_elapsed_ms(coder->table->start_time_ms);
	if (!sim_is_over(coder->table) || state == BURNED_OUT)
		printf("%lld %d %s\n", time, coder->id, state_to_str(state));
	pthread_mutex_unlock(&coder->table->log_mutex);
}
