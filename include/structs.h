#ifndef STRUCTS_H

#define STRUCTS_H

typedef struct s_pos
{
	int		x;
	int		y;
	int		facing;
}			t_pos;

typedef struct s_img
{
	int		height;
	int		width;
	void	*img_floor;
	void	*img_player;
	void	*img_player_up;
	void	*img_player_left;
	void	*img_player_right;
	void	*img_exit;
	void	*img_wall;
	void	*img_collectible;
}			t_img;

typedef struct s_game
{
	void	*mlx;
	void	*mlx_win;
	char	**map;
	int		player_count;
	int		exit_count;
	int		collectible_count;
	int		xlen;
	int		ylen;
	int		width;
	int		height;
	size_t	moves;
	t_img	img;
	t_pos	player;
}			t_game;


#endif