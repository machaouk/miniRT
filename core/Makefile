NAME = minirt

SRCS = main.c ../cosmos/tuple.c ../cosmos/matrix.c ../cosmos/color.c \
	../cosmos/transformation.c ../cosmos/ray_sphere.c\
	../cosmos/light.c ../cosmos/xmalloc.c ../cosmos/world.c\
	../cosmos/planes.c ../cosmos/shadows.c ../cosmos/reflection.c\
	../cosmos/intersect.c ../cosmos/patterns.c  ../cosmos/cylinder.c\
	parsing/parsing.c parsing/clean.c parsing/camera.c parsing/lighting.c\
	parsing/ambient.c parsing/sphere.c parsing/plane.c parsing/cylinderr.c\
	gnl/get_next_line.c gnl/get_next_line_utils.c \
	scenes/circle.c scenes/clock.c scenes/make_scene.c\
	scenes/scene_plane.c scenes/reflection_scene.c\

	
OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror #-g -fsanitize=address
LDFLAGS = -lm
LIBS = -L ./minilibx-linux -lmlx -lX11 -lXext
LIBFT = ./libft/libft.a

all:$(NAME)

$(LIBFT):
	make -C ./libft

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME) $(LIBFT) $(LDFLAGS)

clean:
	rm -f $(OBJS)
	make -C ./libft fclean

fclean: clean
	rm -f $(NAME)

re: fclean all
.SECONDARY:$(OBJS)
.PHONY : all clean fclean re
