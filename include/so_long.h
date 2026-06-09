#ifndef SO_LONG_H

#define SO_LONG_H

#define NAME "So_long"
#define BUFFER_SIZE 512

/* facing values */

#define DEFAULT 0
#define LEFT 1
#define RIGHT 2
#define UP 3

/* map values */

#define WALL '1'
#define FLOOR '0'
#define PLAYER 'P'
#define EXIT 'E'
#define COLLECTIBLE 'C'

/* assets */

#define IMG_WIDTH 32
#define IMG_PLAYER "./textures/player.xpm"
#define IMG_PLAYER_UP "./textures/player_up.xpm"
#define IMG_PLAYER_LEFT "./textures/player_left.xpm"
#define IMG_PLAYER_RIGHT "./textures/player_right.xpm"
#define IMG_FLOOR "./textures/dirt.xpm"
#define IMG_WALL "./textures/grass.xpm"
#define IMG_COLLECTIBLE "./textures/egg.xpm"
#define IMG_EXIT "./textures/chest.xpm"

/* includes */

#include "libft.h"
#include "../lib/ft_printf/ft_printf.h"
#include "../lib/minilibx-linux/mlx.h"
#include <fcntl.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include "structs.h"

/* keyboard */

#define K_ESC 65307
#define K_W 119
#define K_A 97
#define K_S 115
#define K_D 100
#define K_LEFT 65361
#define K_RIGHT 65363
#define ON_KEYPRESS 2
#define MASK_KEYPRESS (1L << 0)
#define ON_DESTROY 17

// main

int			main(int argc, char **argv);
void		init_game(t_game **game);
int			error_exit(t_game *game);
void		set_player_pos(t_game *game, int x, int y);

// map

char		**get_map(char *filepath);
bool		check_map(t_game *game);
bool		set_counts(t_game *game);
bool		check_ber(char *filepath);

// map utils

bool		check_and_set_map_len(t_game *game);
void		tab_append(char ***map, char *line);
void		*ft_realloc(void *ptr, size_t old_size, size_t new_size);

// maps checks

bool		check_wall_and_rect(t_game *game);
bool		check_counts(t_game *game);

// check access

bool		check_access(t_game *game);
bool		**malloc_visited(int xlen, int ylen);
void		reset_visited(bool **visited, int xlen, int ylen);
void		free_visited(bool **visited, int ylen);

// game

void		game_core(t_game *game);
int			key_press(int keycode, void *param);
int			clean_game_exit(t_game *game);
void		handle_esc(t_game *game);
void		update_and_print_moves(t_game *game);

// moves

void		handle_up(t_game *game);
void		handle_down(t_game *game);
void		handle_left(t_game *game);
void		handle_right(t_game *game);

// render

int			render(t_game *game);
void		draw_player(t_game *game, int x, int y);
void		draw_floor(t_game *game, int x, int y);

// assets

void		set_textures(t_game *game);
bool		textures_exist(void);
void		put_img(t_game *game, void *img, int x, int y);

// utils

void		ft_error(char *message);
void		free_tab(char **tab);
size_t		tab_len(char **tab);
char		*get_next_line2(int fd);

#endif