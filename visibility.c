
#include "skyscraper.h"

/*
 * Counts how many buildings are visible from left to right.
 *
 * A building is considered visible when it is taller than every
 * building previously encountered in the row.
 */
int	ft_count_visible_left(int row [4])
{
	int	i;
	int	bigger;
	int	visible;

	i = 0;
	bigger = 0;
	visible = 0;
	while (i < 4)
	{
		if (row[i] > bigger)
		{
			bigger = row[i];
			visible++;
		}
		i++;
	}
	return (visible);
}

/*
 * Counts how many buildings are visible from right to left.
 *
 * The row is traversed in reverse order. A building is counted
 * whenever its height is greater than the tallest building seen
 * so far from that direction.
 */
int	ft_count_visible_right(int row [4])
{
	int	i;
	int	bigger;
	int	visible;

	i = 3;
	bigger = 0;
	visible = 0;
	while (i >= 0)
	{
		if (row[i] > bigger)
		{
			bigger = row[i];
			visible++;
		}
		i--;
	}
	return (visible);
}

/*
 * Returns the number of buildings visible in a selected row
 * when viewed from left to right.
 */
int	ft_check_row_left(int matrix[4][4], int l)
{
	return (ft_count_visible_left(matrix[l]));
}

/*
 * Returns the number of buildings visible in a selected row
 * when viewed from right to left.
 */
int	ft_check_row_right(int matrix[4][4], int l)
{
	return (ft_count_visible_right(matrix[l]));
}

/*
 * Copies a selected column from the matrix into a one-dimensional
 * array so it can be processed by the visibility functions.
 */
void	ft_take_col(int matrix[4][4], int c, int column[4])
{
	int	i;

	i = 0;
	while (i < 4)
	{
		column[i] = matrix[i][c];
		i++;
	}
}
