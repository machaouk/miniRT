#include "../core/header.h"


t_color reflected_color(t_world w, t_comps c, int remaining)
{
        t_color col;
        t_color col_at;
        t_ray   reflect_ray;

        col = testcolor(0, 0, 0);
        if(remaining <= 0)
                return (col);
        if(scalars_equal((c.material.reflective), 0.0))
                return (col);
        reflect_ray = creat_ray(c.over_point, c.reflectv);
        col_at = color_at(w, reflect_ray, (remaining - 1));
        col = multiply_color(col_at, c.material.reflective);
        return (col);
}

