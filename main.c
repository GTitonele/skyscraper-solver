
#include "skyscraper.h"

/*
 * Entry point of the program.
 *
 * The program expects exactly one argument containing the 16 visibility
 * clues. If the input is valid, the matrix is initialized and the solver
 * searches for a solution.
 *
 * If the input is invalid or no solution can be found, "Error" is printed.
 */
int	main(int argc, char **argv)
{
	int	matrix[4][4];
	int	tips[16];

	if (argc != 2 || !ft_parse(argv[1], tips))
	{
		write(1, "Error\n", 6);
		return (1);
	}
	ft_start_matrix(matrix);
	if (ft_decision(matrix, tips))
	{
		ft_matrix(matrix);
	}
	else
		write(1, "Error\n", 6);
	return (0);
}
