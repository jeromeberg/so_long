#include "so_long.h"

bool	**malloc_visited(int xlen, int ylen)
{
	bool	**visited;
	int		y;
	int		i;

	visited = malloc(sizeof(bool *) * ylen);
	if (!visited)
		return (NULL);
	y = 0;
	while (y < ylen)
	{
		visited[y] = malloc(sizeof(bool) * xlen);
		if (!visited[y])
		{
			i = 0;
			while (i < y)
			{
				free(visited[i]);
				i++;
			}
			free(visited);
			return (NULL);
		}
		y++;
	}
	return (visited);
}

void	reset_visited(bool **visited, int xlen, int ylen)
{
	int	y;
	int	x;

	y = 0;
	while (y < ylen)
	{
		x = 0;
		while (x < xlen)
		{
			visited[y][x] = false;
			x++;
		}
		y++;
	}
}

void	free_visited(bool **visited, int ylen)
{
	int	y;

	y = 0;
	while (y < ylen)
	{
		free(visited[y]);
		y++;
	}
	free(visited);
}
