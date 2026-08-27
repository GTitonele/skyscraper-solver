
#include "skyscraper.h"

//Writes a single character to standard output.
void	ft_putchar(char c)
{
	write (1, &c, 1);
}

/*
 * Initializes every cell of the 4x4 board with zero.
 * A zero represents an empty cell during the solving process.
 */
void	ft_start_matrix(int matrix[4][4])
{
	int	l;
	int	c;

	l = 0;
	while (l < 4)
	{
		c = 0;
		while (c < 4)
		{
			matrix[l][c] = 0;
			c++;
		}
		l++;
	}
}

/*
 * Prints the completed board to standard output.
 * Values in each row are separated by a single space.
 */
void	ft_matrix(int matrix[4][4])
{
	int	l;
	int	c;

	l = 0;
	while (l < 4)
	{
		c = 0;
		while (c < 4)
		{
			ft_putchar (matrix[l][c] + '0');
			if (c < 3)
			{
				ft_putchar (' ');
			}
			c++;
		}
		ft_putchar ('\n');
		l++;
	}
}
