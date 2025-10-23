NAME = minirt

SRCS = main.c ../cosmos/tuple.c ../cosmos/matrix.c ../cosmos/color.c \
	../cosmos/transformation.c ../cosmos/ray_sphere.c clean.c\
	../cosmos/light.c ../cosmos/xmalloc.c ../cosmos/world.c\
	../cosmos/planes.c ../cosmos/shadows.c ../cosmos/reflection.c\
	../cosmos/intersect.c\
	scenes_expl/circle.c scenes_expl/clock.c scenes_expl/make_scene.c\
	scenes_expl/scene_plane.c scenes_expl/reflection_scene.c  ../cosmos/patterns.c \
	 ../cosmos/cylinder.c  ../cosmos/cone.c  scenes_expl/make_cyl.c\

	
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
