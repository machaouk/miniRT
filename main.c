#include "header.h"


void print_matrix(t_matrix m)
{
    for (int i = 0; i < m.rows; i++)
    {
        for (int j = 0; j < m.colums; j++)
            printf("%.2f ", m.array[i][j]);
        printf("\n");
    }
}

void print_tuple(const char *label, t_tuple t)
{
    printf("%s(%f, %f, %f, %f)\n", label, t.x, t.y, t.z, t.w);
}
void print_color(const char *label, t_color t)
{
    printf("%s(%f, %f, %f)\n", label, t.red, t.green, t.blue);
}

void print_ray(t_ray r)
{
    printf("Ray:\n");
    print_tuple("  origin: ", r.origin);
    print_tuple("  direction: ", r.direction);
}

// void    print_matrix(t_matrix m)
// {
//     int i;
//     int j;

//     i = 0;
//     while(i < 4)
//     {
//         j = 0;
//         while(j < 4)
//         {
//             printf("%.0f, ", m.array[i][j]);
//             j++;
//         }
//         printf("\n");
//         i++;
//     }
// }


// int main(void)
// {
//     // circle();
//     // whole_scene();
//     scene_plane();
//     // reflection_scene();
//     return 0;
// }


// int main(void)
// {
//     // circle();
//     // whole_scene();
//     // scene_plane();
//     reflection_scene();
//     return 0;
// }
int     main(int argc, char **argv)
{
    t_data  data;
    ft_memset(&data, 0, sizeof(t_data));
    parse_data(&data, argc, argv);
    printf("executes nicely\n");
    ft_destroy(&data, NULL);
    return (0);
}

