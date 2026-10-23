/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabde-so <gabde-so@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:21:57 by gabde-so          #+#    #+#             */
/*   Updated: 2026/10/19 03:23:23 by gabde-so         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_config	*parser_args(int argc, char **argv)
{
	t_config	*data;
	int			i;

	if (argc != 9)
		return (NULL);
	i = 1;
	while (i <= 7)
	{
		if (is_positive_number(argv[i]) != 0)
			return (NULL);
		if (i <= 6 && atoi(argv[i]) == 0)
			return (NULL);
		i++;
	}
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
		return (NULL);
	data = malloc(sizeof(t_config));
	if (!data)
		return (NULL);
	fill_config(argv, data);
	return (data);
}

void	fill_config(char **args, t_config *data)
{
	t_scheduler_type	s_type;

	data->n_coders = atoi(args[1]);
	data->time_to_burnout = atoi(args[2]);
	data->time_to_compile = atoi(args[3]);
	data->time_to_debug = atoi(args[4]);
	data->time_to_refactor = atoi(args[5]);
	data->n_compiles_req = atoi(args[6]);
	data->dongle_cooldown = atoi(args[7]);
	if (strcmp(args[8], "fifo") == 0)
		s_type = SCHEDULER_FIFO;
	else
		s_type = SCHEDULER_EDF;
	data->scheduler = s_type;
}

int	is_positive_number(char *s)
{
	int	i;

	if (s[0] == '\0')
		return (-1);
	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (-1);
		i++;
	}
	if (i > 10 || (i == 10 && strcmp(s, "2147483647") > 0))
		return (-1);
	return (0);
}
