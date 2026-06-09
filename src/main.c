#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	*game;

	if (argc != 2)
		return (ft_error("Usage: ./so_long <map.ber>"), 1);
	init_game(&game);
	game->map = get_map(argv[1]);
	if (!game->map)
		return (free(game), 1);
	if (!check_map(game) || !textures_exist())
		return (error_exit(game));
	game->width = (game->xlen + 1) * IMG_WIDTH;
	game->height = (game->ylen + 1) * IMG_WIDTH;
	game->mlx = mlx_init();
	if (!game->mlx)
		return (error_exit(game));
	set_textures(game);
	game_core(game);
	return (1);
}

/* init game values */
void	init_game(t_game **game)
{
	*game = (t_game *)malloc(sizeof(t_game));
	if (!game)
	{
		ft_error("malloc error");
		exit(1);
	}
	(*game)->mlx = NULL;
	(*game)->mlx_win = NULL;
	(*game)->map = NULL;
	(*game)->height = 0;
	(*game)->width = 0;
	(*game)->xlen = 0;
	(*game)->ylen = 0;
	(*game)->collectible_count = 0;
	(*game)->exit_count = 0;
	(*game)->player_count = 0;
	(*game)->moves = 0;
	(*game)->player.x = 0;
	(*game)->player.y = 0;
	(*game)->player.facing = DEFAULT;
}

int	error_exit(t_game *game)
{
	if (game->map != NULL)
		free_tab(game->map);
	free(game);
	exit(1);
	return (1);
}

void	set_player_pos(t_game *game, int x, int y)
{
	game->player.x = x;
	game->player.y = y;
}
