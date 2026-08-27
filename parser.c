
#include "skyscraper.h"

/*
 * Parses and validates the visibility clues received as input.
 *
 * The input must contain exactly 16 single-digit values between 1 and 4,
 * separated by single spaces.
 *
 * Each valid character is converted from its ASCII representation to an
 * integer and stored sequentially in the tips array.
 *
 * Returns 1 when the complete input is valid and 0 otherwise.
 */
int	ft_parse(char *str, int tips [16])
{
	int	i;
	int	p;

	i = 0;
	p = 0;
	while (p < 16)
	{
		if (str[i] < '1' || str[i] > '4')
			return (0);
		tips[p] = str[i] - '0';
		p++;
		i++;
		if (p < 16)
		{
			if (str[i] != ' ')
				return (0);
			i++;
		}
	}
	if (str[i] != '\0')
		return (0);
	return (1);
}
