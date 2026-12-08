#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	t_stats		stats;

	if (argc == 1)
		return (0);
	if (!valid_flags(argc, argv))
		return (write(2, "Error\n", 6), 1);
	if (!init_stacks(&a, &b, argc, argv))
		return (1);
	if (!fill_stack(&a, argc, argv) || has_duplicates(&a))
	{
		free(a.data);
		free(b.data);
		return (write(2, "Error\n", 6), 1);
	}
	ft_bzero(&stats, sizeof(t_stats));
	run_sort(&a, &b, &stats, argv);
	free(a.data);
	free(b.data);
	return (0);
}
