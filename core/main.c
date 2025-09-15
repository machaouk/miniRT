#include "header.h"


void print_matrix(Matrix *m)
{
    for (int i = 0; i < m->rows; i++)
    {
        for (int j = 0; j < m->cols; j++)
            printf("%.5f ", m->array[i][j]);
        printf("\n");
    }
}

void print_tuple(const char *label, Tuple t)
{
    printf("%s(%.1f, %.1f, %.1f, %.1f)\n", label, t.x, t.y, t.z, t.w);
}

void print_ray(ray *r)
{
    printf("Ray:\n");
    print_tuple("  origin: ", r->origin);
    print_tuple("  direction: ", r->direction);
}

int main() {
    // Given s ← sphere()
    sphere s;
    s.id = 1;
    s.center = point(0, 0, 0);

    // And i1 ← intersection(5, s)
    intersection *i1 = ff_intersection(5.0, &s);
    intersection *i2 = ff_intersection(7.0, &s);
    intersection *i3 = ff_intersection(-3.0, &s);
    intersection *i4 = ff_intersection(2.0, &s);
    intersection list[4];
    list[0] = *i1;
    list[1] = *i2;
    list[2] = *i3;
    list[3] = *i4;

    intersections *xs = ff_intersections(4, list);

    // When i ← hit(xs)
    intersection *i = hit(xs);

    // Print the result
    if (i)
        printf("Hit: t = %.1f\n", i->t); // Should print t = 2.0
    else
        printf("No hit found\n");

    free(xs->items);
    free(xs);
    free(i1);
    free(i2);
    free(i3);
    free(i4);
    free(i);
    return 0;
}
























// typedef struct s_point3d
// {
//     double x;
//     double y;
//     double z;
// } t_point3d;


// //analog clock
// int     main(void)
// {
//         void *mlx = mlx_init();
//         void *win = mlx_new_window(mlx, 400, 300, "Clock");

//         int canvas_w = 400;
//         int canvas_h = 300;
//         double scale = 100.0;


//         Tuple p = {0, 0, 1, 1};


//         for (int i = 0; i < 12; i++)
//         {
//                 Tuple temp = p;
//                 Matrix *r = rotation_y(i * M_PI / 6);


//                 temp = multiply_matrix_tuple(*r, temp);


//                 int screen_x = (int)(temp.x * scale + canvas_w / 2);
//                 int screen_y = (int)(temp.z * scale + canvas_h / 2);

//                 mlx_pixel_put(mlx, win, screen_x, screen_y, 0x00FF00);

//                 free_matrix(r); 
//         }

//         mlx_loop(mlx);

//         mlx_destroy_window(mlx, win);
//         mlx_destroy_display(mlx);
//         free(mlx);
//         return 0;
// }