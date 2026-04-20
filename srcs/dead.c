/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dead.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/30 22:19:03 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 04:10:54 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/* Check if every philosopher has eaten the required number of meals. */
int	all_philos_done(t_sim *sim)
{
	int	done;

	pthread_mutex_lock(&sim->check_done);
	done = (sim->philos_done == sim->philo_count);
	pthread_mutex_unlock(&sim->check_done);
	return (done);
}

/* Thread-safe read of the death flag. */
int	is_dead(t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&philo->sim->check_death);
	dead = philo->sim->is_dead;
	pthread_mutex_unlock(&philo->sim->check_death);
	return (dead);
}

/* Called by the monitor loop : check if any philosopher exceeded time_to_die
   since his last meal. If yes, set the death flag and print the death message. */
int	dead_check(t_sim *sim)
{
	int		i;

	i = -1;
	while (++i < sim->philo_count)
	{
		pthread_mutex_lock(&sim->meal_locks[i]);
		if ((current_time() - sim->philos[i].last_meal_time) > sim->time_to_die)
		{
			pthread_mutex_unlock(&sim->meal_locks[i]);
			pthread_mutex_lock(&sim->check_death);
			sim->is_dead = 1;
			pthread_mutex_unlock(&sim->check_death);
			pthread_mutex_lock(&sim->write);
			death_message(&sim->philos[i]);
			pthread_mutex_unlock(&sim->write);
			return (1);
		}
		pthread_mutex_unlock(&sim->meal_locks[i]);
	}
	return (all_philos_done(sim));
}
