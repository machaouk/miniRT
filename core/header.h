#ifndef HEADER_H
#define HEADER_H


#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "minilibx-linux/mlx.h"
#include "libft/libft.h"

# define ESCAPE 65307
#define EPSILON 0.00001


typedef struct t_tuple{
    double x;
    double y;
    double z;
    double w; //if w=1 -> point if w=0 -> vector
} tuple;

typedef struct t_matrix
{
        int     rows;
        int     cols;
        double  **array;
}       matrix;

typedef struct t_ray{
        tuple   origin;
        tuple   direction;
} ray;

typedef struct t_color
{
        double red;
        double green;
        double blue;
}       color;


typedef struct t_canvas
{
        int width;
        int height;
        color *pixels;  // 1D array to store pixels (row-major order)
}       canvas;


typedef struct t_sphere
{
        int     id;
        tuple   center;
        matrix  *transform_s;
}       sphere;

typedef struct t_intersection{
        double          t;
        sphere          *object;
}       intersection;

typedef struct t_intersections
{
        int             count;
        intersection    *items;
}       intersections;

typedef struct s_mlx
{
	void	*mlx;
	void	*win;
	int		width;
	int		height;
        void    *img;
        char    *addr;
        int     bpp;
        int     line_len;
        int     endian;
}       t_mlx;

typedef struct s_window
{
        double  wall_z;
        double  wall_size;
        double  world_y;
        double  world_x;
}       t_window;

typedef struct s_data
{
        t_mlx   mlxb;
        t_window        window;
}       t_data;


//
void     circle(void);
//

void				ft_bzero(void *s, size_t n);
void				*ft_calloc(size_t nmemb, size_t size);
size_t				ft_strlen(const char *s);

tuple   point(double x, double y, double z);
tuple   vector(double x, double y, double z);
bool    scalars_equal(double a, double b);
tuple   subtract_tuples(tuple p2, tuple p1);
tuple   adding_tuples(tuple p2, tuple p1);
tuple   negate(tuple t) ;
tuple   multiply_scalar(tuple t, double scalar);
tuple   divide_scalar(tuple t, double scalar);
double  magnitude(tuple v);
tuple   normalize(tuple v);
double  dot_product(tuple a, tuple b);
tuple   cross(tuple a, tuple b);



color   f_color(double r, double g, double b);
color   add_color(color c1, color c2);
color   subtract_color(color c1, color c2);
color   multiply_color(color c, double scalar);
color   hadamard_product(color c1, color c2);
canvas f_canvas(int width, int height);
void    write_pixel(canvas *c, int x, int y, color col);
color   pixel_at(canvas *c, int x, int y);
void free_canvas(canvas *c);



matrix  *create_matrix(int rows, int cols);
void    free_matrix(matrix *m);
void  transposing_matrix(matrix *a);
tuple  multiply_matrix_tuple(matrix *a, tuple p);
matrix  *multiply_matrix(matrix *a, matrix *b);
bool    comparing_matrix(matrix *a, matrix *b);
matrix  *create_matrix(int rows, int cols);
double  determinant_2x2(matrix a);
matrix  *submatrix(matrix *a, int row, int cols);
double  minor(matrix *a, int row, int column);
double  cofactor(matrix *a, int row, int column);
double  determinat(matrix *a);
matrix  *inverse(matrix *a);
matrix  *identity_matrix(void);


tuple   reflection(tuple p);
tuple   multiply_inverse_scaling(tuple p, double x, double y, double z);
tuple   multiply_scaling(tuple p, double x, double y, double z);
matrix  *scaling(double x,double y,double z);
tuple   multiply_inverse_translation(tuple p, double x, double y, double z);
tuple   multiply_translation(tuple p, double x, double y, double z);
matrix   *translation(double x, double y, double z);
matrix   *rotation_x(double radians);
matrix   *rotation_y(double radians);
matrix   *rotation_z(double radians);
matrix   *shearing(double xy, double xz, double yx, double yz, double zx, double zy);


//sphere
ray     *creat_ray(tuple p, tuple v);
tuple   position(ray r, double t);
intersections        *intersect(sphere *s, ray r);
void    calculet_discriminat(intersections *xs, double a, double b, double c);
intersections   *ff_intersections(int count, intersection *list);
intersection    *ff_intersection(double t, sphere *obj);
intersection    *hit(intersections *xs);
ray     *transform(ray r, matrix *m);
sphere  *creat_sphere(int id);

//clean
void	ft_destroy(t_data *d);
void	ft_free(void **s);
int	ft_close(int keycode, t_data *d);
int	handle_window_close(t_data *d);
void	put_null(t_data *d);


#endif