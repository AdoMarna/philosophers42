/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/29 16:04:08 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 03:34:03 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/* Edge case : only one philosopher, one fork, no way to eat — just wait and die. */
void	one_philo(int time_to_die)
{
	printf("0\t1 has taken a fork\n");
	ft_usleep(time_to_die);
	printf("%d\t1 is dead\n", time_to_die);
}

/* Main loop for each philosopher thread.
   Even philosophers start with a small delay to avoid fork contention at launch. */
void	*philo_life(void *p)
{
	t_philo	*philo;

	philo = (t_philo *)p;
	pthread_mutex_lock(&philo->sim->write);
	pthread_mutex_unlock(&philo->sim->write);
	if (philo->id % 2 == 0)
		ft_usleep(philo->sim->time_to_eat / 2);
	while (!is_dead(philo))
	{
		take_forks(philo);
		eat(philo);
		if (all_philos_done(philo->sim))
			return (NULL);
		go_sleep(philo);
		think(philo);
	}
	return (NULL);
}

/* Spawn all threads, then monitor until someone dies or everyone is done. */
void	launch_simulation(t_sim *sim)
{
	int		i;

	i = -1;
	pthread_mutex_lock(&sim->write);
	while (++i < sim->philo_count)
	{
		sim->philos[i].last_meal_time = current_time();
		pthread_create(&sim->philos[i].thread, NULL,
			&philo_life, (void *)&sim->philos[i]);
	}
	sim->start_time = current_time();
	pthread_mutex_unlock(&sim->write);
	usleep(sim->time_to_die * 1000);
	while (dead_check(sim) == 0)
		usleep(5000);
	join_threads(sim);
}
