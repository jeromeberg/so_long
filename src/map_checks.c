#include "so_long.h"

/* check if map is enclosed by walls and is rectangular */
bool	check_wall_and_rect(t_game *game)
{
	size_t	row;
	size_t	col;

	col = 0;
	row = 1;
	while (game->map[0][col])
	{
		if (game->map[0][col] != WALL || game->map[game->ylen][col] != WALL)
			return (ft_error("Map: map not enclosed by walls"), false);
		col++;
	}
	while (game->map[row])
	{
		if ((int)ft_strlen(game->map[row]) != (game->xlen + 1))
			return (ft_error("Map: map is not rectangular"), false);
		if (game->map[row][0] != WALL || game->map[row][game->xlen] != WALL)
			return (ft_error("Map: map not enclosed by walls"), false);
		row++;
	}
	return (true);
}

/* check counts (player, exit, collectible) */
bool	check_counts(t_game *game)
{
	if (game->player_count != 1)
		return (ft_error("Map: map must have 1 player"), false);
	else if (game->exit_count != 1)
		return (ft_error("Map: map must have 1 exit"), false);
	else if (game->collectible_count < 1)
		return (ft_error("Map: map must have at least 1 collectible item"),
			false);
	return (true);
}

/* INT_MAX / IMG_WIDTH bc if map is bigger window init will fail */
bool	check_and_set_map_len(t_game *game)
{
	size_t	xlen;
	size_t	ylen;

	xlen = ft_strlen(game->map[0]) - 1;
	ylen = tab_len(game->map) - 1;
	if ((xlen + 1) >= (INT_MAX / IMG_WIDTH) || (ylen + 1) >= (INT_MAX
			/ IMG_WIDTH))
	{
		return (ft_error("Map: map is too big"), false);
	}
	game->xlen = (int)xlen;
	game->ylen = (int)ylen;
	return (true);
}
