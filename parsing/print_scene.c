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

// --- Scene Summary ---
// Ambient:
//   Color: (1.0, 1.0, 1.0), Ratio: 0.2

// Camera:
//   Point: (0.0, 1.5, -5.0)
//   Direction: (0.0, 0.0, 1.0)
//   FOV: 1.046667
//   Warning: FOV very small, camera may appear ultra-zoomed

// Light:
//   Point: (-3.9, 7.0, -10.0)
//   Color: (1.0, 1.0, 1.0)
//   Ratio: 0.6

// Sphere:
//   Center: (-0.5, 1.0, 0.5)
//   Color: (1.0, 0.0, 0.0)
//   Diameter: 1.0

// Plane:
//   Point: (0.0, 0.0, 0.0)
//   Normal: (0.0, 1.0, 0.0)
//   Color: (1.0, 0.0, 0.882)
// --------------------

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
                print_tuple("   Direction: ", data.world.obj[i].shape.cyl.direction);
                print_color("   Color: ", data.world.obj[i].shape.cyl.material.color);
                printf("   Radius: %.2f\n", data.world.obj[i].shape.cyl.radius);
                printf("   Height: %.2f\n", data.world.obj[i].shape.cyl.height);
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
                printf("Object %d == ", i);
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
            printf("Light %d:\n", i);
            print_color("   Color: ", data.world.light[i].intensity);
            print_tuple("   Point: ", data.world.light[i].position);
            i++;
        }
        printf("\n");
        print_objct(data);
}
