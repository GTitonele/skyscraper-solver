
#include "skyscraper.h"

/*
 * Checks whether a value can be placed at a given position.
 *
 * The value is valid only if it does not already exist in the
 * selected row or column.
 *
 * Returns 1 when the placement is valid and 0 otherwise.
 */
int	ft_check_place(int matrix[4][4], int row, int column, int value)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (matrix[row][i] == value)
			return (0);
		if (matrix[i][column] == value)
			return (0);
		i++;
	}
	return (1);
}

/*
 * Searches the matrix for the next empty position.
 *
 * Empty cells are represented by 0. When one is found, its row
 * and column are stored through the provided pointers.
 *
 * Returns 1 when an empty cell is found and 0 when the matrix is full.
 */
int	ft_empty(int matrix[4][4], int *row, int *column)
{
	int	l;
	int	c;

	l = 0;
	while (l < 4)
	{
		c = 0;
		while (c < 4)
		{
			if (matrix[l][c] == 0)
			{
				*row = l;
				*column = c;
				return (1);
			}
			c++;
		}
		l++;
	}
	return (0);
}

/*
 * Solves the puzzle recursively using backtracking.
 *
 * The function finds the next empty cell and tries each possible
 * value from 1 to 4. A value is placed only if it does not violate
 * the row and column constraints.
 *
 * If a recursive attempt cannot lead to a valid solution, the cell
 * is reset to 0 and the next value is tested.
 *
 * When no empty cells remain, all visibility clues are checked.
 * Returns 1 when a valid solution is found and 0 otherwise.
 */
int	ft_decision(int matrix[4][4], int tips [16])
{
	int	row;
	int	column;
	int	value;

	if (!ft_empty(matrix, &row, &column))
	{
		return (ft_check_tips(matrix, tips));
	}
	value = 1;
	while (value <= 4)
	{
		if (ft_check_place(matrix, row, column, value))
		{
			matrix[row][column] = value;
			if (ft_decision(matrix, tips))
				return (1);
			matrix[row][column] = 0;
		}
		value++;
	}
	return (0);
}
