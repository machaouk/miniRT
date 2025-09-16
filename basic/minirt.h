#ifndef MINIRT_H
#define MINIRT_H

#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>

#define EPSILON 0.00001

typedef struct s_tuple
{
    double x;
    double y;
    double z;
    double w;
}   t_tuple;

typedef struct
{
    t_tuple position;
    t_tuple velocity;
}   projectile;

typedef struct
{
    t_tuple gravity;
    t_tuple wind;
}   env;
typedef struct s_matrix
{
    int rows;
    int colums;
    double **array;
}   t_matrix;

typedef struct s_color
{
    double red;
    double green;
    double blue;
} t_color;

typedef struct s_canvas
{
    int with;
    int hight;
    t_color *pixel;    
} t_canvas;



t_tuple point(double x, double y, double z, double w);
t_tuple vector(double x, double y, double z, double w);
t_tuple comparison(double x, double y, double z);
double det_big_matrix(t_matrix *m);
t_matrix *translation_matrix(double x, double y, double z);
t_matrix *create_matrix(int rows, int colums);
void ft_free_matrix(t_matrix *matrix);
t_tuple multi_matrix_tuple(t_matrix m, t_tuple t);
t_matrix *inverse(t_matrix *m);
t_matrix *multiplying_matrix(t_matrix *a, t_matrix *b);
t_tuple  Normalization(t_tuple a);
t_tuple substracting(t_tuple a, t_tuple b);

#endif
