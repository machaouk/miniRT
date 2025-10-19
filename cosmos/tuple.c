#include "../core/header.h"

t_tuple   point(double x, double y, double z)
{
        t_tuple   t;

        t.x = x;
        t.y = y;
        t.z = z;
        t.w = 1.0;
        return (t);
}

t_tuple   vector(double x, double y, double z)
{
        t_tuple   t;

        t.x = x;
        t.y = y;
        t.z = z;
        t.w = 0.0;
        return (t);
}


bool    scalars_equal(double a, double b)
{
        if (fabs(a - b) < EPSILON)
                return (true);
        else
                return (false);
}

//to find direction between p1 and p2
t_tuple   subtract_tuples(t_tuple p2, t_tuple p1)
{
        t_tuple   v;

        v.x = p2.x - p1.x;
        v.y = p2.y - p1.y;
        v.z = p2.z - p1.z;
        v.w = p2.w - p1.w;
        return v;
}

//p1 is point and p2 is a vector 
t_tuple   adding_tuples(t_tuple p2, t_tuple p1)
{
        t_tuple   v;

        v.x = p1.x + p2.x;
        v.y = p1.y + p2.y;
        v.z = p1.z + p2.z;
        v.w = p1.w + p2.w;
        return v;
}

//Negating a tuple flips its direction
t_tuple   negate(t_tuple t) 
{
        t_tuple       result;

        result.x = -t.x;
        result.y = -t.y;
        result.z = -t.z;
        result.w = t.w;

        return (result);
}

t_tuple   multiply_scalar(t_tuple t, double scalar)
{
        t_tuple   result;

        result.x = t.x * scalar;
        result.y = t.y * scalar;
        result.z = t.z * scalar;
        result.w = t.w;
        return (result);
}

t_tuple   divide_scalar(t_tuple t, double scalar)
{
        t_tuple   result;

        result.x = t.x / scalar;
        result.y = t.y / scalar;
        result.z = t.z / scalar;
        result.w = t.w;
        return (result);
}

double  magnitude(t_tuple v)
{
        double  sum_of_squares;

        sum_of_squares = (v.x * v.x) + (v.y * v.y) + (v.z * v.z);
        return (sqrt(sum_of_squares));
}

t_tuple   normalize(t_tuple v)
{
        double  mag;
        t_tuple  result;
        
        mag = magnitude(v); // find the length first
        if(scalars_equal(mag, 0.0))
        {
            result.x = 0.0;
            result.y = 0.0;
            result.z = 0.0;
            result.w = v.w;
            return result;
        }
        result.x = v.x / mag; // divide each component by the length
        result.y = v.y / mag;
        result.z = v.z / mag;
        result.w = v.w; 
        return result;
}

double  dot_product(t_tuple a, t_tuple b)
{
        double  dot;

        dot = (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
        return (dot);
}

t_tuple   cross(t_tuple a, t_tuple b)
{
        t_tuple   result;

        result.x = a.y * b.z - a.z * b.y;
        result.y = a.z * b.x - a.x * b.z;
        result.z = a.x * b.y - a.y * b.x;
        result.w = 0.0; // always a vector
        return result;
}

bool    tuple_equal(t_tuple a, t_tuple b)
{
        if(scalars_equal(a.x, b.x) && scalars_equal(a.y, b.y)
                && scalars_equal(a.z, b.z) && scalars_equal(a.w, b.w))
                return (true);
        else
                return (false);
        return (true);
}
