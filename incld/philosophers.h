#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# define WRONG_INPUT "Wrong arguments!\n"

# include <sys/time.h>
# include <pthread.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>

/* One philosopher : his personal data and a pointer to the shared simulation */
typedef struct s_philo
{
	long long			last_meal_time;
	int					id;
	int					left_fork;
	int					right_fork;
	int					meals_remaining;
	pthread_t			thread;
	struct s_sim		*sim;
}						t_philo;

/* Shared simulation data : timing rules, death flag, mutexes, philosophers array */
typedef struct s_sim
{
	long long			start_time;
	int					meals_per_philo;
	int					philos_done;
	int					is_dead;
	int					philo_count;
	int					time_to_die;
	int					time_to_eat;
	int					time_to_sleep;
	pthread_mutex_t		write;
	pthread_mutex_t		check_done;
	pthread_mutex_t		check_death;
	pthread_mutex_t		*meal_locks;
	pthread_mutex_t		*forks;
	t_philo				*philos;
}						t_sim;

// time.c
long long	time_elapsed(long long start, long long now);
long long	current_time(void);
void		ft_usleep(int ms);

// inits.c
t_sim		*init_simulation(char **av);
void		*init_mutexes(t_sim *sim);
void		init_philos(t_sim *sim);

// libft.c
void		ft_putstr(char *str);
int			ft_atoi(char *str);

// parsing.c
int			check_args(char **str, int count);

// routine.c
void		launch_simulation(t_sim *sim);
void		one_philo(int time_to_die);
void		*philo_life(void *p);

// actions.c
void		take_forks(t_philo *philo);
void		go_sleep(t_philo *philo);
void		think(t_philo *philo);
void		eat(t_philo *philo);

// free.c
void		join_threads(t_sim *sim);
void		destroy_mutexes(t_sim *sim);
void		set_free(t_sim *sim);

// dead.c
int			all_philos_done(t_sim *sim);
int			is_dead(t_philo *philo);
int			dead_check(t_sim *sim);

// message.c
void		death_message(t_philo *philo);
void		log_action(t_philo *philo, char *message);

#endif
