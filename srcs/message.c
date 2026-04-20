/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   message.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/31 00:11:09 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 03:56:55 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/* Print death message — called with write mutex already locked by the caller. */
void	death_message(t_philo *philo)
{
	long long	ms;

	ms = time_elapsed(philo->sim->start_time, current_time());
	printf("%lld\t%d is dead\n", ms, philo->id);
}

/* Print a timestamped action log, but only if the philosopher is still alive. */
void	log_action(t_philo *philo, char *message)
{
	long long	ms;

	ms = time_elapsed(philo->sim->start_time, current_time());
	if (is_dead(philo))
		return ;
	pthread_mutex_lock(&philo->sim->write);
	printf("%lld\t%d%s", ms, philo->id, message);
	pthread_mutex_unlock(&philo->sim->write);
}
