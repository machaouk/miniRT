#include "header.h"


// void print_matrix(t_matrix m)
// {
//     for (int i = 0; i < m.rows; i++)
//     {
//         for (int j = 0; j < m.colums; j++)
//             printf("%.5f ", m.array[i][j]);
//         printf("\n");
//     }
// }

// void print_tuple(const char *label, tuple t)
// {
//     printf("%s(%.1f, %.1f, %.1f, %.1f)\n", label, t.x, t.y, t.z, t.w);
// }

// void print_ray(ray *r)
// {
//     printf("Ray:\n");
//     print_tuple("  origin: ", r->origin);
//     print_tuple("  direction: ", r->direction);
// }

// int main() {
//     ray *r = creat_ray(point(1, 2, 3), vector(0, 1, 0));
//     matrix  *m = scaling(2, 3, 4);
//     ray *r2 = transform(*r, m);

//     print_tuple("r.origin", r2->origin);
//     print_tuple("r.direction", r2->direction);

//     free_matrix(m);
//     free(r);
//     free(r2);
//     return 0;
// }

int     main(void)
{
        circle();
}


// int main(void)
// {
//     t_world w = default_world();
//     t_ray r = creat_ray(point(0, 0, -5), vector(0, 0, 1));
//     t_intersections xs = intersect_world(w, r);

//     if (!xs.valid) {
//         printf("intersect_world returned invalid\n");
//         return 1;
//     }

//     printf("intersections count = %d\n", xs.count);
//     for (int i = 0; i < xs.count; ++i) {
//         printf("t[%d] = %.1f\n", i, xs.items[i].t);
//     }

//     return 0;
// }