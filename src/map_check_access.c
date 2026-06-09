#include "so_long.h"

static bool	check_access_condition(t_game *game, bool **visited, int x, int y);
static bool	can_reach(t_game *game, int x, int y, bool **visited);
static bool	can_reach_exit(t_game *game, int x, int y, bool **visited);

/* Check if exit and collectibles are accessible using dfs */
bool	check_access(t_game *game)
{
	bool	**visited;
	int		x;
	int		y;

	visited = malloc_visited(game->xlen, game->ylen);
	if (!visited)
		return (ft_error("Malloc failed"), false);
	y = 0;
	while (y < game->ylen)
	{
		x = 0;
		while (x < game->xlen)
		{
			if (!check_access_condition(game, visited, x, y))
				return (false);
			x++;
		}
		y++;
	}
	free_visited(visited, game->ylen);
	return (true);
}

static bool	check_access_condition(t_game *game, bool **visited, int x, int y)
{
	if (game->map[y][x] == COLLECTIBLE || game->map[y][x] == EXIT)
	{
		reset_visited(visited, game->xlen, game->ylen);
		if (game->map[y][x] == EXIT)
		{
			if (!can_reach_exit(game, x, y, visited))
			{
				free_visited(visited, game->ylen);
				return (ft_error("Map: can't access exit"), false);
			}
		}
		else if (!can_reach(game, x, y, visited))
		{
			free_visited(visited, game->ylen);
			return (ft_error("Map: can't access collectibles"), false);
		}
	}
	return (true);
}

static bool	can_reach(t_game *game, int x, int y, bool **visited)
{
	if (x < 0 || y < 0 || x >= game->xlen || y >= game->ylen)
		return (false);
	if (game->map[y][x] == WALL || game->map[y][x] == EXIT || visited[y][x])
		return (false);
	visited[y][x] = true;
	if (game->player.x == x && game->player.y == y)
		return (true);
	if (can_reach(game, x - 1, y, visited) || can_reach(game, x + 1, y, visited)
		|| can_reach(game, x, y - 1, visited) || can_reach(game, x, y + 1,
			visited))
		return (true);
	return (false);
}

/* same as can_reach but for checking exit (exit doesnt return false) */
static bool	can_reach_exit(t_game *game, int x, int y, bool **visited)
{
	if (x < 0 || y < 0 || x >= game->xlen || y >= game->ylen)
		return (false);
	if (game->map[y][x] == WALL || visited[y][x])
		return (false);
	visited[y][x] = true;
	if (game->player.x == x && game->player.y == y)
		return (true);
	if (can_reach_exit(game, x - 1, y, visited) || can_reach_exit(game, x + 1,
			y, visited) || can_reach_exit(game, x, y - 1, visited)
		|| can_reach_exit(game, x, y + 1, visited))
		return (true);
	return (false);
}
