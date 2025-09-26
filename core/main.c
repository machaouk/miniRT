#include "header.h"


void print_matrix(t_matrix m)
{
    for (int i = 0; i < m.rows; i++)
    {
        for (int j = 0; j < m.colums; j++)
            printf("%.5f ", m.array[i][j]);
        printf("\n");
    }
}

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

// int     main(void)
// {
//         circle();
// }



// | -0.50709 | 0.50709 | 0.67612 | -2.36643 |
// | 0.76772 | 0.60609 | 0.12122 | -2.82843 |
// | -0.35857 | 0.59761 | -0.71714 | 0.00000 |
// | 0.00000 | 0.00000 | 0.00000 | 1.00000 |

int main(void)
{
    t_tuple from = point(1, 3, 2);
    t_tuple to = point(4, -2, 8);
    t_tuple up = vector(1, 1, 0);

    t_matrix    m = view_transform(from, to, up);
    // t_matrix    s = translation(0, 0, -8);
    print_matrix(m);
    // printf("-------------------------\n");
    // print_matrix(s);

    return 0;
}