#include "../core/header.h"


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

t_color testcolor(double red, double green, double blue)
{
    t_color c;

    c.red = red;
    c.green = green;
    c.blue = blue;
    return(c);
}

t_color addition_color(t_color firt_color, t_color sec_color)
{
    t_color mix;

    mix.red = firt_color.red + sec_color.red;
    mix.green = firt_color.green + sec_color.green;
    mix.blue = firt_color.blue + sec_color.blue;
    return (mix);
}

t_color substract_color(t_color firt_color, t_color sec_color)
{
    t_color mix;

    mix.red = firt_color.red - sec_color.red;
    mix.green = firt_color.green - sec_color.green;
    mix.blue = firt_color.blue - sec_color.blue;
    return (mix);
}

t_color multiply_color(t_color color, double coeff)
{
    t_color mix;

    mix.red = color.red * coeff;
    mix.green = color.green * coeff;
    mix.blue = color.blue * coeff;
    return (mix);
}

t_color multiply_two_color(t_color firt_color, t_color sec_color)
{
    t_color mix;

    mix.red = firt_color.red * sec_color.red;
    mix.green = firt_color.green * sec_color.green;
    mix.blue = firt_color.blue * sec_color.blue;
    return (mix);
}

t_canvas create_canvas(int w, int h)
{
    t_canvas c;
    c.with = w;
    c.hight = h;

    // Initialize pixels to black
    for (int i = 0; i < w * h; i++) {
        c.pixel[i] = testcolor(0, 0, 0);
    }
    return c;
}


void write_pixel(t_canvas *canvas, int x, int y, t_color color)
{
    if (x >= 0 && x < canvas->with && y >= 0 && y < canvas->hight)
    {
        canvas->pixel[y * canvas->with + x] = color;
    }
}

t_color read_color_pix(t_canvas *canvas, int x, int y)
{
    if (x >= 0 && x < canvas->with && y >= 0 && y < canvas->hight)
    {
        return canvas->pixel[y * canvas->with + x];
    }
    return testcolor(0, 0, 0); // default black if out of range
}


