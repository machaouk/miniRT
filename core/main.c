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

// Scenario: The reflected color at the maximum recursive depth
// - Given w ← default_world()
// - And shape ← plane() with:
// - | material.reflective | 0.5 |
// 5 | transform | translation(0, -1, 0) |
// - And shape is added to w
// - And r ← ray(point(0, 0, -3), vector(0, -√2/2, √2/2))
// - And i ← intersection(√2, shape)
// - When comps ← prepare_computations(i, r)
// 10 And color ← reflected_color(w, comps, 0)
// - Then color = color(0, 0, 0)

// int     main()
// {
//         t_world w = default_world();
//         t_plane p = create_plane(1);
//         p.material.reflective = 0.5;
//         p.transform_p = translation(0, -1, 0);
//         w.count = 3;
//         w.obj[2] = plane_obj(p);
//         t_ray   r = creat_ray(point(0, 0, -3), vector(0, (-sqrt(2))/2, sqrt(2)/2));

//         t_intersection i = ff_intersection(sqrt(2),  w.obj[2]);
//         t_comps c = prepare_computations(i, r);
//         t_color color = reflected_color(w, c, 0);
//         printf("color(%.5f, %.5f, %.5f)\n", color.red, color.green, color.blue);
//         return 0;
// }



int main(void)
{
    // circle();
    whole_scene();
    printf("Done!\n");
//     // scene_plane();
    // reflection_scene();
    return 0;
}