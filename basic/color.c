#include "minirt.h"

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
    t_canvas canvas;
    int index = 0;
    int pixels;

    canvas.with = w;
    canvas.hight = h;

    pixels = h * w;
    canvas.pixel = (t_color *)malloc(sizeof(t_color) * pixels);
    if (!canvas.pixel)
    {
        canvas.with = 0;
        canvas.hight = 0;
        return canvas;
    }
    while (index < pixels)
    {
        canvas.pixel[index] = testcolor(0, 0, 0);
        index++;
    }
    return(canvas);
}

void write_pixel(t_canvas *canvas, int x, int y, t_color color)
{
    canvas->pixel[y * canvas->with + x] = color;
}

t_color read_color_pix(t_canvas *canvas, int x, int y)
{
    return canvas->pixel[y * canvas->with + x];
}
