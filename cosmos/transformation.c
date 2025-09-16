#include "../core/header.h"


matrix   *translation(double x, double y, double z)
{
        matrix  *m;

        m = create_matrix(4, 4);
        if(!m)
                return (NULL);
        m->array[0][0] = 1.0;
        m->array[1][1] = 1.0;
        m->array[2][2] = 1.0;
        m->array[3][3] = 1.0;
        m->array[0][3] = x;
        m->array[1][3] = y;
        m->array[2][3] = z;

        return (m);
}

//moves a point
tuple   multiply_translation(tuple p, double x, double y, double z)
{
        matrix  *m;
        tuple   t;

        m = translation(x, y, z);
        t = multiply_matrix_tuple(*m, p);
        free_matrix(m);
        return (t);
}

//moves points in reverse
tuple   multiply_inverse_translation(tuple p, double x, double y, double z)
{
        matrix  *m;
        matrix  *inev;
        tuple   t;

        m = translation(x, y, z);
        inev = inverse(*m);
        t = multiply_matrix_tuple(*inev, p);
        free_matrix(m);
        free_matrix(inev);
        return (t);
}

//make the image larger or smaller in size
matrix  *scaling(double x, double y, double z)
{
        matrix  *m;

        m = create_matrix(4, 4);
                if(!m)
                return (NULL);
        m->array[0][0] = x;
        m->array[1][1] = y;
        m->array[2][2] = z;
        m->array[3][3] = 1.0;

        return (m);
}

tuple   multiply_scaling(tuple p, double x, double y, double z)
{
        matrix  *m;
        tuple   t;

        m = scaling(x, y, z);
        t = multiply_matrix_tuple(*m, p);
        free_matrix(m);
        return (t);
}


tuple   multiply_inverse_scaling(tuple p, double x, double y, double z)
{
        matrix  *m;
        tuple   t;
        matrix  *inev;

        m = scaling(x, y, z);
        inev = inverse(*m);
        t = multiply_matrix_tuple(*inev, p);
        free_matrix(m);
        free_matrix(inev);
        return (t);
}

tuple   reflection(tuple p)
{
        tuple   r;

        r = multiply_scaling(p, -1, 1, 1);
        return (r);
}




//radian pass as (M_PI / 4 = (degrees))
matrix   *rotation_x(double radians)
{
        matrix   *r;

        r = create_matrix(4, 4);
        if(!r)
                return (NULL);
        r->array[0][0] = 1;
        r->array[1][1] = cos(radians);
        r->array[1][2] = -sin(radians);
        r->array[2][1] = sin(radians);
        r->array[2][2] = cos(radians);
        r->array[3][3] = 1;

        // y = p.y * cos(radians) - p.z * sin(radians);
        // z = p.y * sin(radians) + p.z * cos(radians);
        // r = point(p.x, y, z);
        return (r);
}

matrix   *rotation_y(double radians)
{
        matrix   *r;

        r = create_matrix(4, 4);
        if(!r)
                return (NULL);
        r->array[0][0] = cos(radians);
        r->array[0][2] = sin(radians);
        r->array[1][1] = 1;
        r->array[2][0] = -sin(radians);
        r->array[2][2] = cos(radians);
        r->array[3][3] = 1;
        // x = p.x * cos(radians) + p.z * sin(radians);
        // z = -(p.x) * sin(radians) + p.z * cos(radians);
        // r = point(x, p.y, z);
        return (r);
}

matrix   *rotation_z(double radians)
{
        matrix   *r;

        r = create_matrix(4, 4);
        if(!r)
                return (NULL);
        r->array[0][0] = cos(radians);
        r->array[0][1] = -sin(radians);
        r->array[1][0] = sin(radians);
        r->array[1][1] = cos(radians);
        r->array[2][2] = 1;
        r->array[3][3] = 1;
        // x = p.x * cos(radians) - p.y * sin(radians);
        // y = p.x * sin(radians) + p.y * cos(radians);
        // r = point(x, y, p.z);
        return (r);
}

tuple   multiply_rotation(tuple p, double radains, char c)
{
        matrix  *m;
        tuple   t;

        m = NULL;
        if(c == 'x')
                m = rotation_x(radains);
        else if(c == 'y')
                m = rotation_y(radains);
        else if(c == 'z')
                m = rotation_z(radains);
        t = multiply_matrix_tuple(*m, p);
        free_matrix(m);
        return (t);
}

matrix   *shearing(double xy, double xz, double yx, double yz, double zx, double zy)
{
        matrix   *r;

        r = create_matrix(4, 4);
        if(!r)
                return (NULL);
        r->array[0][0] = 1;
        r->array[0][1] = xy;
        r->array[0][2] = xz;
        r->array[1][0] = yx;
        r->array[1][1] = 1;
        r->array[1][2] = yz;

        r->array[2][0] = zx;
        r->array[2][1] = zy;
        r->array[2][2] = 1;
        r->array[3][3] = 1;
        // x = p.x + (xy * p.y) + (xz * p.z);
        // y = p.y + (yx * p.x) + (yz * p.z);
        // z = p.z + (zx * p.x) + (zy * p.y);
        return (r);
}

tuple   multiply_shearing(tuple p, double xy, double xz, double yx, double yz, double zx, double zy)
{
        matrix  *m;
        tuple   t;

        m = shearing(xy, xz, yx, yz, zx, zy);
        t = multiply_matrix_tuple(*m, p);
        free_matrix(m);
        return (t);
}
