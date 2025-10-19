NAME = libft.a

SRCS = ft_calloc.c ft_strlen.c ft_bzero.c ft_isalnum.c ft_memset.c\
	ft_strcmp.c ft_isspace.c ft_isalpha.c ft_isdigit.c\
	ft_split.c ft_strlcpy.c ft_atoi.c ft_strchr.c\

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror

all : $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
.SECONDARY:$(OBJS)
.PHONY : all clean fclean re