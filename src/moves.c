#include "so_long.h"

static bool	can_move(t_game *game, int x, int y);

void	handle_up(t_game *game)
{
	if (can_move(game, game->player.x, game->player.y - 1))
	{
		game->player.facing = UP;
		game->map[game->player.y][game->player.x] = FLOOR;
		game->player.y--;
		game->map[game->player.y][game->player.x] = PLAYER;
		update_and_print_moves(game);
	}
}

void	handle_down(t_game *game)
{
	if (can_move(game, game->player.x, game->player.y + 1))
	{
		game->player.facing = DEFAULT;
		game->map[game->player.y][game->player.x] = FLOOR;
		game->player.y++;
		game->map[game->player.y][game->player.x] = PLAYER;
		update_and_print_moves(game);
	}
}

void	handle_left(t_game *game)
{
	if (can_move(game, game->player.x - 1, game->player.y))
	{
		game->player.facing = LEFT;
		game->map[game->player.y][game->player.x] = FLOOR;
		game->player.x--;
		game->map[game->player.y][game->player.x] = PLAYER;
		update_and_print_moves(game);
	}
}

void	handle_right(t_game *game)
{
	if (can_move(game, game->player.x + 1, game->player.y))
	{
		game->player.facing = RIGHT;
		game->map[game->player.y][game->player.x] = FLOOR;
		game->player.x++;
		game->map[game->player.y][game->player.x] = PLAYER;
		update_and_print_moves(game);
	}
}

/* check if player can move, handle collect and exit */
static bool	can_move(t_game *game, int x, int y)
{
	if (game->map[y][x] == WALL)
		return (false);
	if (game->map[y][x] == COLLECTIBLE)
		game->collectible_count--;
	if (game->map[y][x] == EXIT && game->collectible_count > 0)
		return (false);
	if (game->map[y][x] == EXIT && game->collectible_count == 0)
	{
		game->moves++;
		ft_printf("Success in %d moves!\n", game->moves);
		clean_game_exit(game);
	}
	return (true);
}
