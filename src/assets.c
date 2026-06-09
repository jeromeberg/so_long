#include "so_long.h"

static bool	try_read_file(char *filepath);

/* set textures from xpm file */
void	set_textures(t_game *game)
{
	game->img.img_wall = mlx_xpm_file_to_image(game->mlx, IMG_WALL,
			&(game->img.width), &(game->img.height));
	game->img.img_floor = mlx_xpm_file_to_image(game->mlx, IMG_FLOOR,
			&(game->img.width), &(game->img.height));
	game->img.img_exit = mlx_xpm_file_to_image(game->mlx, IMG_EXIT,
			&(game->img.width), &(game->img.height));
	game->img.img_collectible = mlx_xpm_file_to_image(game->mlx,
			IMG_COLLECTIBLE, &(game->img.width), &(game->img.height));
	game->img.img_player = mlx_xpm_file_to_image(game->mlx, IMG_PLAYER,
			&(game->img.width), &(game->img.height));
	game->img.img_player_up = mlx_xpm_file_to_image(game->mlx, IMG_PLAYER_UP,
			&(game->img.width), &(game->img.height));
	game->img.img_player_left = mlx_xpm_file_to_image(game->mlx,
			IMG_PLAYER_LEFT, &(game->img.width), &(game->img.height));
	game->img.img_player_right = mlx_xpm_file_to_image(game->mlx,
			IMG_PLAYER_RIGHT, &(game->img.width), &(game->img.height));
}

void	put_img(t_game *game, void *img, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->mlx_win, img, game->img.width * x,
		game->img.height * y);
}

/* check if textures exist and are readable */
bool	textures_exist(void)
{
	int		i;
	char	*assets[9];

	assets[0] = IMG_WALL;
	assets[1] = IMG_FLOOR;
	assets[2] = IMG_EXIT;
	assets[3] = IMG_PLAYER;
	assets[4] = IMG_PLAYER_UP;
	assets[5] = IMG_PLAYER_RIGHT;
	assets[6] = IMG_PLAYER_LEFT;
	assets[7] = IMG_COLLECTIBLE;
	assets[8] = NULL;
	i = 0;
	while (assets[i])
	{
		if (!try_read_file(assets[i]))
			return (ft_error("Cannot access texture file"), false);
		i++;
	}
	return (true);
}

static bool	try_read_file(char *filepath)
{
	int	fd;

	fd = open(filepath, O_RDONLY);
	if (fd < 0)
		return (false);
	if (read(fd, NULL, 0) == -1)
	{
		close(fd);
		return (false);
	}
	close(fd);
	return (true);
}
