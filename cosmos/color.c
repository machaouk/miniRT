#include "../core/header.h"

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

int     convert_color(t_color c)
{
        int r = (int)(fmin(fmax(c.red, 0.0), 1.0) * 255);
        int g = (int)(fmin(fmax(c.green, 0.0), 1.0) * 255);
        int b = (int)(fmin(fmax(c.blue, 0.0), 1.0) * 255);
        return (r << 16) | (g << 8) | b;
}

// t_canvas create_canvas(int w, int h)
// {
//     t_canvas c;
//     c.width = w;
//     c.height = h;

//     // Initialize pixels to black
//     // for (int i = 0; i < w * h; i++) {
//     //     c.pixel[i] = testcolor(0, 1, 0);
//     // }
//     return c;
// }

void    write_pixel(t_mlx mlx, int x, int y, int color)
{
    char    *dst;

    dst = mlx.addr + (y * ( mlx.line_len) + x * ((mlx.bpp) / 8));
    *(unsigned int*)dst = color;
}

    // char    *dst;
    // int     bytes_per_pixel;
    // int     max_x;

    // if (!mlx.addr)
    //     return;
    // if (x < 0 || y < 0)
    //     return;
    // bytes_per_pixel = mlx.bpp / 8;
    // if (bytes_per_pixel <= 0)
    //     return;
    // max_x = mlx.line_len / bytes_per_pixel;
    // if (x >= max_x)
    //     return;

    // dst = mlx.addr + (y * mlx.line_len + x * bytes_per_pixel);
    // if (bytes_per_pixel == 4)
    // {
    //     *(unsigned int*)dst = (unsigned int)color;
    // }
    // else if (bytes_per_pixel == 3)
    // {
    //     /* store 3 bytes taking into account endian */
    //     if (mlx.endian == 0)
    //     {
    //         dst[0] = (color) & 0xFF;
    //         dst[1] = (color >> 8) & 0xFF;
    //         dst[2] = (color >> 16) & 0xFF;
    //     }
    //     else
    //     {
    //         dst[0] = (color >> 16) & 0xFF;
    //         dst[1] = (color >> 8) & 0xFF;
    //         dst[2] = (color) & 0xFF;
    //     }
    // }
    // else
    // {
    //     /* fallback: write as much as fits (up to 4 bytes) */
    //     *(unsigned int*)dst = (unsigned int)color;
    // }
// void write_pixel(t_canvas *canvas, int x, int y, t_color color)
// {
//     if (x >= 0 && x < canvas->width && y >= 0 && y < canvas->height)
//     {
//         canvas->pixel[y * canvas->width + x] = color;
//     }
// }

// t_color read_color_pix(t_canvas *canvas, int x, int y)
// {
//     if (x >= 0 && x < canvas->width && y >= 0 && y < canvas->height)
//     {
//         return canvas->pixel[y * canvas->width + x];
//     }
//     return testcolor(0, 0, 0); // default black if out of range
// }


