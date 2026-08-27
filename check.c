
#include "skyscraper.h"

/*
 * Checks the visibility of a column from top to bottom.
 *
 * The selected column is copied into a temporary array and then
 * evaluated from left to right, which corresponds to the top view.
 */
int	ft_check_column_top(int matrix[4][4], int c)
{
	int	column [4];

	ft_take_col (matrix, c, column);
	return (ft_count_visible_left(column));
}

/*
 * Checks the visibility of a column from bottom to top.
 *
 * The selected column is copied into a temporary array and then
 * evaluated from right to left, which corresponds to the bottom view.
 */
int	ft_check_column_bottom(int matrix[4][4], int c)
{
	int	column [4];

	ft_take_col(matrix, c, column);
	return (ft_count_visible_right(column));
}

/*
 * Validates all 16 visibility clues against the completed matrix.
 *
 * The clues are organized as follows:
 * tips[0..3]   -> columns viewed from the top
 * tips[4..7]   -> columns viewed from the bottom
 * tips[8..11]  -> rows viewed from the left
 * tips[12..15] -> rows viewed from the right
 *
 * Returns 1 when every clue matches the matrix and 0 otherwise.
 */
int	ft_check_tips(int matrix[4][4], int tips [16])
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (ft_check_column_top(matrix, i) != tips [i])
			return (0);
		if (ft_check_column_bottom(matrix, i) != tips [4 + i])
			return (0);
		if (ft_check_row_left(matrix, i) != tips [8 + i])
			return (0);
		if (ft_check_row_right(matrix, i) != tips [12 + i])
			return (0);
		i++;
	}
	return (1);
}
