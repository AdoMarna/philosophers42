/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inits.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/29 00:48:20 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 04:13:09 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/* Assign each philosopher his id, his forks index and a pointer to the sim.
   Last philosopher's right fork wraps back to index 0 to close the circle. */
void	init_philos(t_sim *sim)
{
	int		i;

	i = -1;
	sim->is_dead = 0;
	while (++i < sim->philo_count)
	{
		sim->philos[i].id = i + 1;
		sim->philos[i].left_fork = i;
		sim->philos[i].right_fork = i + 1;
		sim->philos[i].last_meal_time = 0;
		sim->philos[i].meals_remaining = sim->meals_per_philo;
		if (i + 1 == sim->philo_count)
			sim->philos[i].right_fork = 0;
		sim->philos[i].sim = sim;
	}
}

/* Allocate and init all mutexes : one fork per philosopher,
   one meal lock per philosopher, plus the shared write/done/death locks. */
void	*init_mutexes(t_sim *sim)
{
	int		i;

	i = -1;
	sim->forks = malloc(sizeof(pthread_mutex_t) * sim->philo_count);
	if (!sim->forks)
		return (set_free(sim), NULL);
	while (++i < sim->philo_count)
		pthread_mutex_init(&sim->forks[i], NULL);
	sim->meal_locks = malloc(sizeof(pthread_mutex_t) * sim->philo_count);
	if (!sim->meal_locks)
		return (set_free(sim), NULL);
	i = -1;
	while (++i < sim->philo_count)
		pthread_mutex_init(&sim->meal_locks[i], NULL);
	pthread_mutex_init(&sim->write, NULL);
	pthread_mutex_init(&sim->check_done, NULL);
	pthread_mutex_init(&sim->check_death, NULL);
	return (NULL);
}

/* Parse arguments, allocate the simulation struct and call init functions. */
t_sim	*init_simulation(char **av)
{
	t_sim	*sim;

	sim = malloc(sizeof(t_sim));
	if (!sim)
		return (NULL);
	sim->philo_count = ft_atoi(av[1]);
	sim->time_to_die = ft_atoi(av[2]);
	sim->time_to_eat = ft_atoi(av[3]);
	sim->time_to_sleep = ft_atoi(av[4]);
	sim->philos_done = 0;
	sim->philos = malloc(sizeof(t_philo) * sim->philo_count);
	if (!sim->philos)
		return (free(sim), NULL);
	if (av[5])
		sim->meals_per_philo = ft_atoi(av[5]);
	else
		sim->meals_per_philo = -1;
	sim->is_dead = 0;
	init_mutexes(sim);
	init_philos(sim);
	return (sim);
}
