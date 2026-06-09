#include "so_long.h"

void	game_core(t_game *game)
{
	game->mlx_win = mlx_new_window(game->mlx, game->width, game->height, NAME);
	if (!game->mlx_win)
	{
		free(game->mlx);
		error_exit(game);
	}
	mlx_loop_hook(game->mlx, &render, game);
	mlx_hook(game->mlx_win, ON_KEYPRESS, MASK_KEYPRESS, &key_press, game);
	mlx_hook(game->mlx_win, ON_DESTROY, 0, &clean_game_exit, game);
	mlx_loop(game->mlx);
	clean_game_exit(game);
}

/* clean exit game */
int	clean_game_exit(t_game *game)
{
	if (game->map != NULL)
		free_tab(game->map);
	mlx_destroy_image(game->mlx, game->img.img_wall);
	mlx_destroy_image(game->mlx, game->img.img_floor);
	mlx_destroy_image(game->mlx, game->img.img_exit);
	mlx_destroy_image(game->mlx, game->img.img_collectible);
	mlx_destroy_image(game->mlx, game->img.img_player);
	mlx_destroy_image(game->mlx, game->img.img_player_up);
	mlx_destroy_image(game->mlx, game->img.img_player_left);
	mlx_destroy_image(game->mlx, game->img.img_player_right);
	mlx_destroy_window(game->mlx, game->mlx_win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	free(game);
	exit(0);
	return (0);
}

int	key_press(int keycode, void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (keycode == K_ESC)
		handle_esc(game);
	if (keycode == K_W)
		handle_up(game);
	if (keycode == K_A)
		handle_left(game);
	if (keycode == K_D)
		handle_right(game);
	if (keycode == K_S)
		handle_down(game);
	if (keycode == K_LEFT)
		handle_left(game);
	if (keycode == K_RIGHT)
		handle_right(game);
	return (0);
}

void	handle_esc(t_game *game)
{
	clean_game_exit(game);
}

void	update_and_print_moves(t_game *game)
{
	game->moves++;
	if (game->moves >= INT_MAX)
	{
		ft_error("Too many moves...");
		clean_game_exit(game);
		return ;
	}
	ft_printf("%d\n", (int)game->moves);
}
