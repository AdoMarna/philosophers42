/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarna <amarna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/31 16:21:06 by amarna            #+#    #+#             */
/*   Updated: 2023/01/02 03:27:10 by amarna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	think(t_philo *philo)
{
	log_action(philo, " is thinking\n");
}

void	go_sleep(t_philo *philo)
{
	log_action(philo, " is sleeping\n");
	ft_usleep(philo->sim->time_to_sleep);
}

/* Take both forks with deadlock prevention : last philosopher picks right fork
   first to break the circular wait that would freeze all threads. */
void	take_forks(t_philo *philo)
{
	t_sim	*sim;

	sim = philo->sim;
	if (philo->id == sim->philo_count)
		pthread_mutex_lock(&sim->forks[philo->right_fork]);
	else
		pthread_mutex_lock(&sim->forks[philo->left_fork]);
	log_action(philo, " has taken a fork\n");
	if (philo->id == sim->philo_count)
		pthread_mutex_lock(&sim->forks[philo->left_fork]);
	else
		pthread_mutex_lock(&sim->forks[philo->right_fork]);
	log_action(philo, " has taken a fork\n");
}

/* Update last meal time under lock, eat, release forks, decrement meal counter.
   When meals_remaining hits 0, increment the shared philos_done counter. */
void	eat(t_philo *philo)
{
	t_sim	*sim;

	sim = philo->sim;
	pthread_mutex_lock(&sim->meal_locks[philo->id - 1]);
	philo->last_meal_time = current_time();
	pthread_mutex_unlock(&sim->meal_locks[philo->id - 1]);
	log_action(philo, " is eating\n");
	ft_usleep(sim->time_to_eat);
	if (philo->id == sim->philo_count)
	{
		pthread_mutex_unlock(&sim->forks[philo->right_fork]);
		pthread_mutex_unlock(&sim->forks[philo->left_fork]);
	}
	else
	{
		pthread_mutex_unlock(&sim->forks[philo->left_fork]);
		pthread_mutex_unlock(&sim->forks[philo->right_fork]);
	}
	philo->meals_remaining--;
	if (philo->meals_remaining == 0)
	{
		pthread_mutex_lock(&sim->check_done);
		sim->philos_done++;
		pthread_mutex_unlock(&sim->check_done);
	}
}
