/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_ops.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 11:14:42 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/16 16:35:59 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	smaller(int a, int b);
static int	larger(int a, int b);

int	take_dongles(t_coder *coder)
{
	int	first_id;
	int	second_id;

	first_id = smaller(coder->left_dongle_id, coder->right_dongle_id);
	second_id = larger(coder->left_dongle_id, coder->right_dongle_id);
	if (dongle_request(coder, &coder->table->dongles[first_id - 1]) != 0)
		return (-1);
	if (first_id != second_id
		&& dongle_request(coder, &coder->table->dongles[second_id - 1]) != 0)
		return (-1);
	if (dongle_acquire(coder, &coder->table->dongles[first_id - 1]) != 0)
		return (-1);
	log_state(coder, TAKE_A_DONGLE);
	if (first_id == second_id)
	{
		wait_for_dongle(&coder->table->dongles[first_id - 1], coder->table);
		return (-1);
	}
	if (dongle_acquire(coder, &coder->table->dongles[second_id - 1]) != 0)
	{
		dongle_release(coder, &coder->table->dongles[first_id - 1]);
		return (-1);
	}
	log_state(coder, TAKE_A_DONGLE);
	return (0);
}

void	drop_dongles(t_coder *coder)
{
	int	first_id;
	int	second_id;

	first_id = smaller(coder->left_dongle_id, coder->right_dongle_id);
	second_id = larger(coder->left_dongle_id, coder->right_dongle_id);
	dongle_release(coder, &coder->table->dongles[first_id - 1]);
	if (first_id != second_id)
		dongle_release(coder, &coder->table->dongles[second_id - 1]);
}

static int	smaller(int a, int b)
{
	if (a < b)
		return (a);
	return (b);
}

static int	larger(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}
