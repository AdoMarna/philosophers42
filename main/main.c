#include "philosophers.h"

int	main(int ac, char **av)
{
	t_sim	*sim;

	if ((ac != 5 && ac != 6) || check_args(av, ac))
		return (ft_putstr(WRONG_INPUT), 1);
	if (ft_atoi(av[1]) == 1)
		return (one_philo(ft_atoi(av[2])), 0);
	sim = init_simulation(av);
	launch_simulation(sim);
	set_free(sim);
	return (0);
}
