/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/29 12:13:44 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 03:32:13 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/* Check that all arguments are positive integers. Return 1 if any is invalid. */
int	check_args(char **str, int count)
{
	int	arg;
	int	c;

	arg = 1;
	while (arg < count)
	{
		c = 0;
		while (str[arg][c])
		{
			if (str[arg][c] < '0' || str[arg][c] > '9')
				return (1);
			c++;
		}
		arg++;
	}
	return (0);
}
