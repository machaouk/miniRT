// #include "../core/header.h"


// color   f_color(double r, double g, double b)
// {
//     color c = {r, g, b};
//     return c;
// }

// color   add_color(color c1, color c2)
// {
//         color       result;

//         result.red = c1.red + c2.red;
//         result.green = c1.green + c2.green;
//         result.blue = c1.blue + c2.blue;

//         return result;
// }

// color   subtract_color(color c1, color c2)
// {
//         color       result;

//         result.red = c1.red - c2.red;
//         result.green = c1.green - c2.green;
//         result.blue = c1.blue - c2.blue;

//         return result;
// }

// color   multiply_color(color c, double scalar)
// {
//         color       result;

//         result.red = c.red * scalar;
//         result.green = c.green * scalar;
//         result.blue = c.blue * scalar;

//         return result;
// }

// // Hadamard product multiply two colors component-wise
// color   hadamard_product(color c1, color c2)
// {
//         color   result;

//         result.red = c1.red * c2.red;
//         result.green = c1.green * c2.green;
//         result.blue = c1.blue * c2.blue;

//         return result;
// }


// canvas f_canvas(int width, int height)
// {
//     canvas c;
//     int total_pixels;
//     int i;

//     c.width = width;
//     c.height = height;

//     total_pixels = width * height;

//     c.pixels = (color *)malloc(sizeof(color) * total_pixels);
//     if (!c.pixels)
//     {
//         fprintf(stderr, "Error: could not allocate memory for canvas\n");
//         exit(1);
//     }

//     // Initialize every pixel to black (0,0,0)
//     for (i = 0; i < total_pixels; i++)
//     {
//         c.pixels[i] = f_color(0, 0, 0);
//     }

//     return c;
// }

// void    write_pixel(canvas *c, int x, int y, color col)
// {
//         int index;

//         index = y * c->width + x;
//         c->pixels[index] = col;
// }

// //read the color at a location in the canvas after writing it
// color   pixel_at(canvas *c, int x, int y)
// {
//         int     index;

//         index = y * c->width + x;
//         return c->pixels[index];
// }


// void free_canvas(canvas *c)
// {
//     free(c->pixels);
//     c->pixels = NULL;
// }