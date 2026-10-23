/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 03:26:19 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/15 00:20:14 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	get_compiles_done(t_coder *coder)
{
	int	value;

	pthread_mutex_lock(&coder->lock);
	value = coder->compiles_done;
	pthread_mutex_unlock(&coder->lock);
	return (value);
}

void	add_compiles_done(t_coder *coder)
{
	pthread_mutex_lock(&coder->lock);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->lock);
}

long long	get_last_compile_start(t_coder *coder)
{
	long long	value;

	pthread_mutex_lock(&coder->lock);
	value = coder->last_compile_start;
	pthread_mutex_unlock(&coder->lock);
	return (value);
}
