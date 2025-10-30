NAME = minirt

SRCS = main.c render/tuple.c render/matrix.c render/color.c render/color_util.c render/transformation_util2.c\
	render/transformation.c render/transformation_util.c render/sphere.c\
	render/light.c render/light_util.c render/xmalloc.c render/world.c\
	render/planes.c render/shadows.c render/reflection.c\
	render/intersect.c render/patterns.c\
	render/patterns_util.c render/cylinder.c\
	render/bump_map.c render/bump_utils.c render/cone.c \
	render/tuple_util.c render/tuple_util2.c render/world_utils.c\
	parsing/parsing.c parsing/clean.c parsing/parse_camera.c \
	parsing/parse_light.c parsing/parse_sphere.c \
	render/matrix_util.c render/matrix_util3.c\
	parsing/parse_plane.c parsing/parse_cylinder.c render/matrix_util2.c\
	parsing/utils.c parsing/ft_atof.c parsing/print_scene.c\
	parsing/parse_textures.c parsing/parse_cone.c parsing/utils2.c\
	parsing/utils3.c\
	lib/gnl/get_next_line.c lib/gnl/get_next_line_utils.c render/intersect_util1.c\
	scenes/circle.c scenes/clock.c scenes/make_scene.c render/intersect_util2.c\
	scenes/scene_plane.c scenes/reflection_scene.c scenes/make_cyl.c\

	
OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror #-g -fsanitize=address
LDFLAGS = -lm
LIBS = -lmlx -lX11 -lXext -O3
LIBFT = ./lib/libft/libft.a

all:$(NAME)

$(LIBFT):
	make -C ./lib/libft

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME) $(LIBFT) $(LDFLAGS)

clean:
	rm -f $(OBJS)
	make -C ./lib/libft fclean

fclean: clean
	rm -f $(NAME)

re: fclean all
.SECONDARY:$(OBJS)
.PHONY: all clean fclean re