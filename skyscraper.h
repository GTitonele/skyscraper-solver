
#ifndef SKYSCRAPER_H
# define SKYSCRAPER_H
# include <unistd.h>

/*
 * OUTPUT
 * Handles character output to the standard output.
 */
void	ft_putchar(char c);

/*
 * BOARD
 * Initializes, prints and extracts data from the 4x4 matrix.
 */
void	ft_start_matrix(int matrix[4][4]);
void	ft_matrix(int matrix[4][4]);
void	ft_take_col(int matrix[4][4], int c, int column[4]);

/*
 * VISIBILITY
 * Counts how many buildings are visible when a row or column
 * is viewed from either direction.
 */
int		ft_count_visible_left(int row [4]);
int		ft_count_visible_right(int row [4]);

/*
 * ROW VALIDATION
 * Calculates the visibility of a row from both directions.
 */
int		ft_check_row_left(int matrix[4][4], int l);
int		ft_check_row_right(int matrix[4][4], int l);

/*
 * COLUMN VALIDATION
 * Calculates the visibility of a column from the top and bottom.
 */
int		ft_check_column_top(int matrix[4][4], int c);
int		ft_check_column_bottom(int matrix[4][4], int c);

/*
 * SOLVER
 * Handles value placement, empty-cell detection and validation
 * of the completed board against the visibility clues.
 */
int		ft_check_place(int matrix[4][4], int row, int column, int value);
int		ft_empty(int matrix[4][4], int *row, int *column);
int		ft_check_tips(int matrix[4][4], int tips [16]);
int		ft_decision(int matrix[4][4], int tips [16]);

/*
 * INPUT
 * Validates and converts the command-line clues into integers.
 */
int		ft_parse(char *str, int tips [16]);

#endif