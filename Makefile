NAME = so_long

SRC_FILES = assets.c game.c get_next_line2.c main.c \
	map_checks.c map_check_access.c map_check_access_utils.c \
	map_utils.c map.c moves.c render.c utils.c \

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC_DIR = src
OBJ_DIR = obj

# libft
LIBFT_DIR = ./lib/libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_FLAGS = -L$(LIBFT_DIR)
LIBFT_INCLUDES = -I$(LIBFT_DIR)

# ft_printf
FT_PRINTF_DIR = ./lib/ft_printf
FT_PRINTF = $(FT_PRINTF_DIR)/ft_printf.a

# minilibx
MLX_DIR = ./lib/minilibx-linux
MLX = $(MLX_DIR)/libmlx.a

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
MLX_INCLUDES = -I./include -I/opt/X11/include -I$(MLX_DIR)
MLX_FLAGS = -L$(MLX_DIR) -lmlx -L/opt/X11/lib -lXext -lX11
else
MLX_INCLUDES = -I./include -I/usr/include -I$(MLX_DIR)
MLX_FLAGS = -L$(MLX_DIR) -lmlx -L/usr/lib/X11 -lXext -lX11
endif

# colors
GREEN = \033[0;32m
NC = \033[0m

OBJ_FILES = $(SRC_FILES:.c=.o)

SRCS = $(addprefix $(SRC_DIR)/,$(SRC_FILES))
OBJS = $(addprefix $(OBJ_DIR)/,$(OBJ_FILES))

RM = rm -f

all: $(NAME)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

$(FT_PRINTF):
	@$(MAKE) -C $(FT_PRINTF_DIR)

# silence warnings from mlx : > /dev/null 2>&1
$(MLX):
	@$(MAKE) -C $(MLX_DIR) > /dev/null 2>&1

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(MLX_INCLUDES) $(LIBFT_INCLUDES) -c $< -o $@

$(NAME): $(OBJS) $(LIBFT) $(FT_PRINTF) $(MLX)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(FT_PRINTF) $(MLX_FLAGS) $(LIBFT_FLAGS) -lm -o $(NAME)
	@echo "$(GREEN)✅ Compiled successfully.$(NC)"

clean:
	@$(RM) $(OBJS)
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@$(MAKE) -C $(FT_PRINTF_DIR) clean
	@$(MAKE) -C $(MLX_DIR) clean
	@echo "$(GREEN)🧹 Cleaned up successfully.$(NC)"

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@$(MAKE) -C $(FT_PRINTF_DIR) fclean
	@echo "$(GREEN)✨ Removed executables successfully.$(NC)"

re: fclean all

# clone mlx from github
mlx:
	@if [ ! -d "$(MLX_DIR)" ]; then \
		echo "🛜 Cloning minilibx-linux..."; \
		git clone https://github.com/42paris/minilibx-linux.git $(MLX_DIR); \
	else \
		echo "❌ minilibx-linux already exists"; \
	fi

.PHONY: all clean fclean re debug mlx