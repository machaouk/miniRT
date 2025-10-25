#include "../header.h"


bool    p_components(char **arr, t_tuple *p, t_color *color, t_tuple *vec)
{
        char    **pt;
        char    **col;
        char    **vect;
        int     lenght;

        lenght = 0;
        pt = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, pt, free_arr);
        if(!pt || lenght != 3 || !switch_tuples(pt, p, NULL, 'p'))
                return (print_error("Invalid coordinate for 'pl'\n"), false);

        vect = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, vect, free_arr);
        if(!vect || lenght != 3 || !switch_tuples(vect, vec, NULL, 'd'))
                 return (print_error("normal vector must be in [-1,1] for 'pl'\n"), false);

        col = ft_split(arr[2], ',', &lenght);
        ft_malloc(0, 1, col, free_arr);
        if(!col || lenght != 3 || !switch_l_tuples(col, color, NULL, 'c'))
                return (print_error("colors must be in [0,255] for 'pl'\n"), false);
        *p = point((*p).x, (*p).y, (*p).z);
        *vec = vector((*vec).x, (*vec).y, (*vec).z);
        *vec = normalize(*vec);
        // print_tuple("pl point",*p);
        // print_color("pl color", *color);
        // print_tuple("pl vector",*vec);
        return (true);
}


t_matrix        rodrigues_matrix(double angle, t_matrix m, t_matrix mm)
{
        t_matrix r;
        double c = cos(angle);
        double s = sin(angle);
        double t = 1.0 - c;

        r = identity_matrix();
        r.array[0][0] = 1+  s * m.array[0][0] + t * mm.array[0][0];
        r.array[0][1] = s * m.array[0][1] + t * mm.array[0][1];
        r.array[0][2] = s * m.array[0][2] + t * mm.array[0][2];
        r.array[1][0] = s * m.array[1][0] + t * mm.array[1][0];
        r.array[1][1] = 1 + s * m.array[1][1] + t * mm.array[1][1];
        r.array[1][2] = s * m.array[1][2] + t * mm.array[1][2];
        r.array[2][0] = s * m.array[2][0] + t * mm.array[2][0];
        r.array[2][1] = s * m.array[2][1] + t * mm.array[2][1];
        r.array[2][2] = 1 + s * m.array[2][2] + t * mm.array[2][2];

        return r;
}

t_matrix        rodrigues_formulaaa(t_tuple old, t_tuple vec)
{
        t_tuple         axis;
        t_matrix        m;
        t_matrix        mm;
        double          angle;

        axis = cross(old, vec);
        if(scalars_equal(magnitude(axis), 0))
                return (identity_matrix());
        axis = normalize(axis);
        angle = acos(dot_product(old, vec));
        m = create_matrix(4, 4);
        m.array[0][1] = -axis.z;
        m.array[0][2] = axis.y;
        m.array[1][0] = axis.z;
        m.array[1][2] = -axis.x;
        m.array[2][0] = -axis.y;
        m.array[2][1] = axis.x;
        mm = multiplying_matrix(m, m);
        return (rodrigues_matrix(angle, m, mm));
}

void create_plane(t_tuple p, t_tuple vec, t_color col, t_data *d)
{
        t_plane pl;
        t_tuple old;
        t_matrix        t;

        ft_memset(&pl, 0, sizeof(t_plane));
        pl.material = material();
        pl.material.color = col;
        pl.point = p;
        pl.normal = vec;
        pl.id = d->world.count;
        pl.valid = true;
        old = normalize(vector(0, 1, 0));
        t = translation(p.x, p.y, p.z);
        if(tuple_equal(vec, old))
                pl.transform_p = t;
        else if(tuple_equal(vec, vector(0, -1, 0)))
                pl.transform_p = multiplying_matrix(t, rotation_x(M_PI));
        else
                pl.transform_p = multiplying_matrix(t, rodrigues_formulaaa(old, vec));
        d->world.obj[d->world.count].type = PLANE;
        d->world.obj[d->world.count].shape.pl = pl;
        d->world.obj[d->world.count].valid = true;
        d->world.count++;
}

bool    post_pl_texture(t_data *d, char **arr, int lenght, int count)
{
        if(lenght > 3 && !parse_texture(d, &d->world.obj[count].shape.pl.bump_img,
                &d->world.obj[count].shape.pl.img ,arr[3]))
                return (false);
        if(lenght == 5 && !parse_texture(d, &d->world.obj[count].shape.pl.bump_img,
                &d->world.obj[count].shape.pl.img ,arr[4]))
                return (false);
        d->world.obj[count].shape.pl.texture = true;
        return (true);
}

bool    fill_plane(t_data *d, char *line)
{
        t_tuple p;
        t_tuple vec;
        t_color color;
        char    **arr;
        int     lenght;
        int     i;

        i = 0;
        if(d->world.count >= MAX_OBJECTS)
                return (print_error("Too many objects\n"), false);
        while(ft_isspace(line[i]))
                i++;
        arr = ft_split(line + 1, ' ', &lenght);
        ft_malloc(0, 1, arr, free_arr);
        if(!arr || (lenght != 3 && lenght != 4 && lenght != 5))
                return (print_error("Invalid params for element: 'pl'\n"), false);
        if(!p_components(arr, &p, &color, &vec))
                return (false);
        create_plane(p, vec, color, d);
        if(lenght > 3 && !post_pl_texture(d, arr, lenght, d->world.count - 1))
                return (false);
        return (true);
}
