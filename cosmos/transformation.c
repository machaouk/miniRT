#include "../core/header.h"

<<<<<<< HEAD
//t_matrix *translation_matrix(double x, double y, double z)
t_matrix translation(double x, double y, double z)
=======

t_matrix translation_matrix(double x, double y, double z)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix matrix;
    matrix = create_matrix(4, 4);
    matrix.array[0][0] = 1.0;
    matrix.array[0][3] = x;
    matrix.array[1][1] = 1.0;
    matrix.array[1][3] = y;
    matrix.array[2][2] = 1.0;
    matrix.array[2][3] = z;
    matrix.array[3][3] = 1.0;
    return(matrix);
}

//moves a point
<<<<<<< HEAD
//t_tuple mult_point_trans(t_tuple p, double x, double y, double z)
t_tuple mult_trans(t_tuple p, double x, double y, double z)
=======
t_tuple mult_point_trans(t_tuple p, double x, double y, double z)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m;
    t_tuple result;

<<<<<<< HEAD
    m = translation(x, y, z);
=======
    m = translation_matrix(x, y, z);
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
    result = multi_matrix_tuple(m, p);
    return (result);
}


//moves points in reverse
<<<<<<< HEAD
//t_tuple mult_pont_inverse_trans(t_tuple p, double x, double y, double z)
t_tuple mult_inverse_trans(t_tuple p, double x, double y, double z)
=======
t_tuple mult_point_inverse_trans(t_tuple p, double x, double y, double z)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m;
    t_matrix m_inverse;
    t_tuple result;

<<<<<<< HEAD
    m = translation(x, y, z);
=======
    m = translation_matrix(x, y, z);
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
    m_inverse = inverse(m);
    result = multi_matrix_tuple(m_inverse, p);
    return (result);
}


//make the image larger or smaller in size
<<<<<<< HEAD
//t_matrix *ft_scaling(double x, double y, double z)
t_matrix scaling(double x, double y, double z)
=======
t_matrix scaling_matrix(double x, double y, double z)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m;

    m = create_matrix(4, 4);
    m.array[0][0] = x;
    m.array[1][1] = y;
    m.array[2][2] = z;
    m.array[3][3] = 1.0;
    return (m);
<<<<<<< HEAD
}
//t_tuple mult_scaling(t_tuple p, double x, double y, double z)
t_tuple mult_scaling(t_tuple p, double x, double y, double z)
{
    t_matrix m;
    t_tuple result;

    m = scaling(x, y, z);
    result = multi_matrix_tuple(m, p);
    return (result);
}

//t_tuple mult_inverse_scaling(t_tuple p, double x, double y, double z)
t_tuple mult_inverse_scaling(t_tuple p, double x, double y, double z)
{
    t_matrix m;
    t_matrix m_inverse;
    t_tuple result;

    m = scaling(x, y, z);
    m_inverse = inverse(m);
    result = multi_matrix_tuple(m_inverse, p);
=======
}

t_tuple mult_scaling(t_tuple p, double x, double y, double z)
{
    t_matrix m;
    t_tuple result;

    m = scaling_matrix(x, y, z);
    result = multi_matrix_tuple(m, p);
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
    return (result);
}


<<<<<<< HEAD
t_tuple reflection(t_tuple p)
{
=======
t_tuple mult_point_inverse_scaling(t_tuple p, double x, double y, double z)
{
    t_matrix m;
    t_matrix m_inverse;
    t_tuple result;

    m = scaling_matrix(x, y, z);
    m_inverse = inverse(m);
    result = multi_matrix_tuple(m_inverse, p);
    return (result);
}


t_tuple reflection_x(t_tuple p)
{
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
    return mult_scaling(p, -1, 1, 1);
}


//radian pass as (M_PI / 4 = (degrees))
<<<<<<< HEAD
t_matrix rotation_x(double r)
=======
t_matrix rotation_x_matrix(double r)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m = create_matrix(4, 4);
    m.array[0][0] = 1;
    m.array[1][1] = cos(r);
    m.array[1][2] = -sin(r);
    m.array[2][1] = sin(r);
    m.array[2][2] = cos(r);
    m.array[3][3] = 1;
    return m;
}

<<<<<<< HEAD
t_matrix rotation_y(double r)
=======
t_matrix rotation_y_matrix(double r)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m = create_matrix(4, 4);
    m.array[0][0] = cos(r);
    m.array[0][2] = sin(r);
    m.array[1][1] = 1;
    m.array[2][0] = -sin(r);
    m.array[2][2] = cos(r);
    m.array[3][3] = 1;
    return m;
}

<<<<<<< HEAD
t_matrix rotation_z(double r)
=======
t_matrix rotation_z_matrix(double r)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m = create_matrix(4, 4);
    m.array[0][0] = cos(r);
    m.array[0][1] = -sin(r);
    m.array[1][0] = sin(r);
    m.array[1][1] = cos(r);
    m.array[2][2] = 1;
    m.array[3][3] = 1;
    return m;
}

<<<<<<< HEAD
t_tuple mult_rotation(t_tuple p, double r, char axis)
=======
t_tuple mult_point_rotation(t_tuple p, double r, char axis)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m;
    t_tuple result;

    if(axis == 'x')
<<<<<<< HEAD
        m = rotation_x(r);
    else if(axis == 'y')
        m = rotation_y(r);
    else if(axis == 'z')
        m = rotation_z(r);
=======
        m = rotation_x_matrix(r);
    else if(axis == 'y')
        m = rotation_y_matrix(r);
    else if(axis == 'z')
        m = rotation_z_matrix(r);
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e

    result = multi_matrix_tuple(m, p);

    return result;
}


<<<<<<< HEAD
t_matrix shearing(double xy, double xz, double yx, double yz, double zx, double zy)
=======
t_matrix shearing_matrix(double xy, double xz, double yx, double yz, double zx, double zy)
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
{
    t_matrix m = create_matrix(4, 4);
    m.array[0][0] = 1; m.array[0][1] = xy; m.array[0][2] = xz;
    m.array[1][0] = yx; m.array[1][1] = 1; m.array[1][2] = yz;
    m.array[2][0] = zx; m.array[2][1] = zy; m.array[2][2] = 1;
    m.array[3][3] = 1;
    return m;
}

<<<<<<< HEAD
t_tuple mult_shearing(t_tuple p, double xy, double xz, double yx, double yz, double zx, double zy)
{
    t_matrix m = shearing(xy, xz, yx, yz, zx, zy);
=======
t_tuple mult_point_shearing(t_tuple p, double xy, double xz, double yx, double yz, double zx, double zy)
{
    t_matrix m = shearing_matrix(xy, xz, yx, yz, zx, zy);
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
    t_tuple result = multi_matrix_tuple(m, p);
    return result;
}

<<<<<<< HEAD
// the last one
=======
// the last one
>>>>>>> 0660b2a9a54ecfaa90cd1afa1157467c62f0383e
