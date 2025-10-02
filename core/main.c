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

// Given r ← ray(point(0, 0, -5), vector(0, 0, 1))
// And s ← test_shape()
// When set_transform(s, scaling(2, 2, 2))
// And xs ← intersect(s, r)
// Then s.saved_ray.origin = point(-5, 0, -5)
// And s.saved_ray.direction = vector(0, 0, 1)


int     main()
{
        t_ray r = creat_ray(point(0, 0, -5), vector(0, 0, 1));
        t_object    obj = test_shape(SPHERE);
        set_transform(&obj,  translation(5, 0, 0));
        t_intersections xs = intersect(obj, r);
        if(xs.valid)
            printf("zozz\n");
        return 0;
}



// int main(void)
// {
//     // circle();
//     whole_scene();

//     return 0;
// }