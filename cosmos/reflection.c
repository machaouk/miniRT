#include "../core/header.h"


// function reflected_color(world, comps)
// if comps.object.material.reflective = 0
// return color(0, 0, 0)
// end if
// reflect_ray ← ray(comps.over_point, comps.reflectv)
// color ← color_at(world, reflect_ray)
// return color * comps.object.material.reflective
// end function

t_color reflected_color(t_world w, t_comps c, int remaining)
{
        t_color col;
        t_color col_at;
        t_ray   reflect_ray;

        // printf("here %d\n", remaining);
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
