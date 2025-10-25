#include "../header.h"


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
    printf("%s(%.2f, %.2f, %.2f)\n", label, t.x, t.y, t.z);
}
void print_color(const char *label, t_color t)
{
    printf("%s(%.2f, %.2f, %.2f)\n", label, t.red, t.green, t.blue);
}

void print_ray(t_ray r)
{
    printf("Ray:\n");
    print_tuple("  origin: ", r.origin);
    print_tuple("  direction: ", r.direction);
}

void    print_type(t_data data, int i, int *s, int *p)
{
        if(data.world.obj[i].type == SPHERE)
        {
                printf("Sphere:\n");
                print_tuple("   Center: ", data.world.obj[i].shape.sp.center);
                print_color("    Color: ", data.world.obj[i].shape.sp.material.color);
                printf("    Radius: %.2f\n", data.world.obj[i].shape.sp.radius);
                (*s)++;
        }
        else if(data.world.obj[i].type == PLANE)
        {
                printf("Plane:\n");
                print_tuple("   Point: ", data.world.obj[i].shape.pl.point);
                print_tuple("   Normal: ", data.world.obj[i].shape.pl.normal);
                print_color("   Color: ", data.world.obj[i].shape.pl.material.color);
                (*p)++;
        }
        else if(data.world.obj[i].type == CYLINDER)
        {
                printf("Cylinder:\n");
                print_tuple("   Center: ", data.world.obj[i].shape.cyl.center);
                print_tuple("   Normal: ", data.world.obj[i].shape.cyl.direction);
                print_color("   Color: ", data.world.obj[i].shape.cyl.material.color);
                printf("    Height: %.2f\n", data.world.obj[i].shape.cyl.height);
                printf("    Radius: %.2f\n", data.world.obj[i].shape.cyl.radius);
                (*p)++;
        }
}

void    print_objct(t_data  data)
{
        int i;
        int s;
        int p;

        i = 0;
        s = 0;
        p = 0;
        while(i < data.world.count)
        {
                printf("Object %d == ", i + 1);
                print_type(data, i, &s, &p);
                printf("\n");
                i++;
        }
        printf("========= RENDERING STARTED =========\n");
        printf("Rendering %d objects (%d spheres, %d plane)...\n", i, s, p);
}

void    print_scene(t_data data)
{
        int     i;

        printf("========= Scene Information =========\n");
        printf("Ambient:\n");
        print_color("   Color: ", data.world.ambient);
        printf("\n");

        printf("Camera:\n");
        print_tuple("   Point: ", data.world.camera.point);
        print_tuple("   Direction: ", data.world.camera.direction);
        printf("    Fov: %.2f\n", data.world.camera.field_of_view);
        printf("\n");

        i = 0;
        while(i < data.world.light_count)
        {
            printf("Light %d:\n", i + 1);
            print_color("   Color: ", data.world.light[i].intensity);
            print_tuple("   Point: ", data.world.light[i].position);
            i++;
        }
        printf("\n");
        print_objct(data);
}
