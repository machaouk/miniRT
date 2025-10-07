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

void print_tuple(const char *label, t_tuple t)
{
    printf("%s(%.1f, %.1f, %.1f, %.1f)\n", label, t.x, t.y, t.z, t.w);
}

void print_ray(t_ray r)
{
    printf("Ray:\n");
    print_tuple("  origin: ", r.origin);
    print_tuple("  direction: ", r.direction);
}

// Scenario: A ray intersecting a plane from above
// Given p ← plane()
// And r ← ray(point(0, 1, 0), vector(0, -1, 0))
// When xs ← local_intersect(p, r)
// Then xs.count = 1
// And xs[0].t = 1
// And xs[0].object = p
// Scenario: A ray intersecting a plane from below
// Given p ← plane()
// And r ← ray(point(0, -1, 0), vector(0, 1, 0))
// When xs ← local_intersect(p, r)
// Then xs.count = 1
// And xs[0].t = 1
// And xs[0].object = p

// int     main()
// {
//         t_plane p = create_plane(1);
//         t_ray   r = creat_ray(point(0, 0, 0), vector(0, 0, 1));

//         t_intersections xs = pl_intersect(p, r);
//         printf("count %d\n %.1f\n", xs.count, xs.items[0].t);
//         return 0;
// }



int main(void)
{
    // circle();
    // whole_scene();
    // scene_plane();
    reflection_scene();
    return 0;
}