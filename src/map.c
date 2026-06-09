#include "so_long.h"

static bool	set_counts_condition(t_game *game, int i, int j);

/* returns map */
char	**get_map(char *filepath)
{
	int		fd;
	char	**map;
	char	*line;

	map = NULL;
	if (!check_ber(filepath))
		return (NULL);
	fd = open(filepath, O_RDONLY);
	if (fd == -1)
		return (ft_error("Map: cannot open file / not found"), NULL);
	line = get_next_line2(fd);
	while (line != NULL)
	{
		tab_append(&map, line);
		free(line);
		line = get_next_line2(fd);
	}
	if (line != NULL)
		free(line);
	close(fd);
	if (map == NULL)
		return (ft_error("Map: empty map"), NULL);
	return (map);
}

/* check_and_set_map_len must be used before other checks */
bool	check_map(t_game *game)
{
	if (!check_and_set_map_len(game))
		return (false);
	if (!set_counts(game))
		return (false);
	if (!check_counts(game) || !check_wall_and_rect(game)
		|| !check_access(game))
	{
		return (false);
	}
	return (true);
}

/* check if map is .ber */
bool	check_ber(char *filepath)
{
	size_t	len;

	len = ft_strlen(filepath);
	if (len < 4 || ft_strncmp(filepath + len - 4, ".ber",
			ft_strlen(filepath)) != 0)
	{
		ft_error("Map: must be a .ber file");
		return (false);
	}
	return (true);
}

/* set counts, start position, xlen and ylen, some checks */
bool	set_counts(t_game *game)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			if (!set_counts_condition(game, i, j))
				return (false);
			j++;
		}
		i++;
	}
	return (true);
}

static bool	set_counts_condition(t_game *game, int i, int j)
{
	if (game->map[i][j] == PLAYER)
	{
		game->player_count++;
		if (game->player_count > 1)
			return (ft_error("Map: map must have only 1 player"), false);
		set_player_pos(game, j, i);
	}
	else if (game->map[i][j] == COLLECTIBLE)
	{
		if (game->collectible_count >= INT_MAX)
			return (ft_error("Map: too many collectibles"), false);
		game->collectible_count++;
	}
	else if (game->map[i][j] == EXIT)
	{
		game->exit_count++;
		if (game->exit_count > 1)
			return (ft_error("Map: map must have only 1 exit"), false);
	}
	return (true);
}
