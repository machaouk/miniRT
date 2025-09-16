#include "minirt.h"

t_matrix *translation_matrix(double x, double y, double z)
{
    t_matrix *matrix;
    matrix = create_matrix(4, 4);
    if(!matrix)
        return (NULL);
    matrix->array[0][0] = 1.0;
    matrix->array[0][1] = 0.0;
    matrix->array[0][2] = 0.0;
    matrix->array[0][3] = x;
    matrix->array[1][0] = 0.0;
    matrix->array[1][1] = 1.0;
    matrix->array[1][2] = 0.0;
    matrix->array[1][3] = y;
    matrix->array[2][0] = 0.0;
    matrix->array[2][1] = 0.0;
    matrix->array[2][2] = 1.0;
    matrix->array[2][3] = z;
    matrix->array[3][0] = 0.0;
    matrix->array[3][1] = 0.0;
    matrix->array[3][2] = 0.0;
    matrix->array[3][3] = 1.0;
    return(matrix);
}

// int main(void)
// {
//     t_matrix *t = translation_matrix(5, -3, 2);

//     double point[4] = {-3, 4, 5, 1};
//     double result[4] = {0};

//     for (int i = 0; i < 4; i++)
//         for (int j = 0; j < 4; j++)
//             result[i] += t->array[i][j] * point[j];

//     printf("Translated point = (%.2f, %.2f, %.2f)\n",
//            result[0], result[1], result[2]);

//     return 0;
// }


t_tuple mult_point_trans(t_tuple p, double x, double y, double z)
{
    t_matrix *m;
    t_tuple result;
    m = translation_matrix(x, y, z);
    result = multi_matrix_tuple(*m, p);
    ft_free_matrix(m);
    return (result);
}

t_tuple mult_pont_inverse_trans(t_tuple p, double x, double y, double z)
{
    t_matrix *m;
    t_matrix *m_inverse;
    t_tuple result;
    m = translation_matrix(x, y, z);
    m_inverse = inverse(m);
    result = multi_matrix_tuple(*m_inverse, p);
    ft_free_matrix(m);
    ft_free_matrix(m_inverse);
    return (result);
}

t_matrix *ft_scaling(double x, double y, double z)
{
    t_matrix *m;

    m = create_matrix(4, 4);
    if(!m)
        return(NULL);
    m->array[0][0] = x;
    m->array[0][0] = 0.0;
    m->array[0][0] = 0.0;
    m->array[0][0] = 0.0;
    m->array[1][0] = 0.0;
    m->array[1][1] = y;
    m->array[1][2] = 0.0;
    m->array[1][3] = 0.0;
    m->array[2][0] = 0.0;
    m->array[2][1] = 0.0;
    m->array[2][2] = z;
    m->array[2][3] = 0.0;
    m->array[3][0] = 0.0;
    m->array[3][1] = 0.0;
    m->array[3][2] = 0.0;
    m->array[3][3] = 1;
    return(m);
}

t_tuple mult_scaling(t_tuple p, double x, double y, double z)
{
    t_matrix *m;
    t_tuple result;
    m = ft_scaling(x, y, z);
    result = multi_matrix_tuple(*m, p);
    ft_free_matrix(m);
    return (result);
}

t_tuple mult_inverse_scaling(t_tuple p, double x, double y, double z)
{
    t_matrix *m;
    t_matrix *m_inverse;
    t_tuple result;
    m = ft_scaling(x, y, z);
    m_inverse = inverse(m);
    result = multi_matrix_tuple(*m_inverse, p);
    ft_free_matrix(m);
    ft_free_matrix(m_inverse);
    return (result);
}

t_tuple Reflection(t_tuple p)
{
    t_tuple result;
    result = mult_scaling(p, -1, 1, 1);
    return (result);
}


t_matrix   *rotation_x(double r)
{
        t_matrix   *result;

        result = create_matrix(4, 4);
        if(!r)
            return (NULL);
        result->array[0][0] = 1;
        result->array[1][1] = cos(r);
        result->array[1][2] = -sin(r);
        result->array[2][1] = sin(r);
        result->array[2][2] = cos(r);
        result->array[3][3] = 1;
        return (result);
}
t_matrix   *rotation_y(double r)
{
        t_matrix   *result;

        result = create_matrix(4, 4);
        if(!r)
            return (NULL);
        result->array[0][0] = cos(r);
        result->array[0][2] = sin(r);
        result->array[1][1] = 1;
        result->array[2][0] = -sin(r);
        result->array[2][2] = cos(r);
        result->array[3][3] = 1;
        return (result);
}

t_matrix   *rotation_z(double r)
{
        t_matrix   *result;

        result = create_matrix(4, 4);
        if(!r)
            return (NULL);
        result->array[0][0] = cos(r);
        result->array[0][1] = -sin(r);
        result->array[1][0] = sin(r);
        result->array[1][1] = cos(r);
        result->array[2][2] = 1;
        result->array[3][3] = 1;
        return (result);
}

t_tuple trans_by_rotation(t_tuple old_tuple, double r, char type_rotation)
{
    t_matrix *m;
    t_tuple new_tuple;

    m = NULL;
    if(type_rotation == 'x')
        m = rotation_x(r);
    else if(type_rotation == 'y')
        m = rotation_y(r);
    else if(type_rotation == 'z')
        m = rotation_z(r);
    new_tuple = multi_matrix_tuple(*m, old_tuple);
    ft_free_matrix(m);
    return(new_tuple);
}

t_matrix *shearing(double xy, double xz, double yx, double yz, double zx, double zy)
{
    t_matrix *result;
    result = create_matrix(4, 4);
    if(!result)
        return (NULL);
    result->array[0][0] = 1;
    result->array[0][1] = xy;
    result->array[0][2] = xz;
    result->array[1][0] = yx;
    result->array[1][1] = 1;
    result->array[1][2] = yz;
    result->array[2][0] = zx;
    result->array[2][1] = zy;
    result->array[2][2] = 1;
    result->array[3][3] = 1;
    return(result);
}

t_tuple trans_by_shearing(t_tuple p, double xy, double xz, double yx, double yz, double zx, double zy)
{
    t_matrix *m;
    t_tuple result;

    m = shearing(xy, xz, yx, yz, zx, zy);
    result = multi_matrix_tuple(*m, p);
    ft_free_matrix(m);
    return(result);
}

t_tuple chain_transformations(t_tuple p, t_matrix *t1, t_matrix *t2, t_matrix *t3)
{
    t_matrix *tmp = multiplying_matrix(t2, t1);
    t_matrix *final = multiplying_matrix(t3, tmp);

    t_tuple result = multi_matrix_tuple(*final, p);

    ft_free_matrix(tmp);
    ft_free_matrix(final);

    return result;
}
