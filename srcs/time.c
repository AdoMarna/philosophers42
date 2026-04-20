/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/30 14:31:23 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 03:34:30 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/* Busy-wait sleep with 200us granularity — more precise than a single usleep. */
void	ft_usleep(int ms)
{
	long long	start;

	start = current_time();
	while (current_time() - start < ms)
		usleep(200);
}

/* Return milliseconds elapsed between start and now. */
long long	time_elapsed(long long start, long long now)
{
	return (now - start);
}

/* Return current time in milliseconds. */
long long	current_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
