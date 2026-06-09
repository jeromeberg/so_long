#include "so_long.h"

static void	render_static(t_game *game);
static void	render_moving(t_game *game);

int	render(t_game *game)
{
	if (game->moves == 0)
		render_static(game);
	render_moving(game);
	return (0);
}

/* render floor and wall */
static void	render_static(t_game *game)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == WALL)
				put_img(game, game->img.img_wall, x, y);
			else if (game->map[y][x] == COLLECTIBLE)
				put_img(game, game->img.img_collectible, x, y);
			else if (game->map[y][x] == EXIT)
				put_img(game, game->img.img_exit, x, y);
			x++;
		}
		y++;
	}
}

/* render moving parts */
static void	render_moving(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == FLOOR)
				draw_floor(game, x, y);
			else if (game->map[y][x] == PLAYER)
				draw_player(game, x, y);
			x++;
		}
		y++;
	}
}

void	draw_player(t_game *game, int x, int y)
{
	if (game->player.facing == LEFT)
		put_img(game, game->img.img_player_left, x, y);
	else if (game->player.facing == RIGHT)
		put_img(game, game->img.img_player_right, x, y);
	else if (game->player.facing == UP)
		put_img(game, game->img.img_player_up, x, y);
	else
		put_img(game, game->img.img_player, x, y);
}

void	draw_floor(t_game *game, int x, int y)
{
	put_img(game, game->img.img_floor, x, y);
}
