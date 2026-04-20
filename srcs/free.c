/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/29 21:20:41 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 03:28:01 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/* Destroy all mutexes : forks, meal locks, and the three shared locks. */
void	destroy_mutexes(t_sim *sim)
{
	int		i;

	i = -1;
	while (++i < sim->philo_count)
		pthread_mutex_destroy(&sim->forks[i]);
	i = -1;
	while (++i < sim->philo_count)
		pthread_mutex_destroy(&sim->meal_locks[i]);
	pthread_mutex_destroy(&sim->write);
	pthread_mutex_destroy(&sim->check_done);
	pthread_mutex_destroy(&sim->check_death);
}

/* Wait for all philosopher threads to finish before freeing memory. */
void	join_threads(t_sim *sim)
{
	int		i;

	i = -1;
	while (++i < sim->philo_count)
		pthread_join(sim->philos[i].thread, NULL);
}

/* Free everything : mutexes first, then heap allocations. */
void	set_free(t_sim *sim)
{
	destroy_mutexes(sim);
	free(sim->meal_locks);
	free(sim->forks);
	free(sim->philos);
	free(sim);
}
