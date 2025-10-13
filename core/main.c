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



// int main(void)
// {
//     // circle();
//     // whole_scene();
//     scene_plane();
//     // reflection_scene();
//     return 0;
// }

int     main(int argc, char **argv)
{
    t_data  data;
    ft_memset(&data, 0, sizeof(t_data));
    parse_data(&data, argc, argv);
    printf("executes nicely\n");
    ft_msg_destroy(&data, NULL);
    return (0);
}