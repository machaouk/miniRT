#include "../core/header.h"



tuple   point(double x, double y, double z)
{
        tuple   t;

        t.x = x;
        t.y = y;
        t.z = z;
        t.w = 1.0;
        return (t);
}

tuple   vector(double x, double y, double z)
{
        tuple   t;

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
tuple   subtract_tuples(tuple p2, tuple p1)
{
        tuple   v;

        v.x = p2.x - p1.x;
        v.y = p2.y - p1.y;
        v.z = p2.z - p1.z;
        v.w = p2.w - p1.w;
        return v;
}

//p1 is point and p2 is a vector 
tuple   adding_tuples(tuple p2, tuple p1)
{
        tuple   v;

        v.x = p1.x + p2.x;
        v.y = p1.y + p2.y;
        v.z = p1.z + p2.z;
        v.w = p1.w + p2.w;
        return v;
}

//Negating a tuple flips its direction
tuple   negate(tuple t) 
{
        tuple       result;

        result.x = -t.x;
        result.y = -t.y;
        result.z = -t.z;
        result.w = t.w;

        return (result);
}

tuple   multiply_scalar(tuple t, double scalar)
{
        tuple   result;

        result.x = t.x * scalar;
        result.y = t.y * scalar;
        result.z = t.z * scalar;
        result.w = t.w;
        return (result);
}

tuple   divide_scalar(tuple t, double scalar)
{
        tuple   result;

        result.x = t.x / scalar;
        result.y = t.y / scalar;
        result.z = t.z / scalar;
        result.w = t.w;
        return (result);
}



double  magnitude(tuple v)
{
        double  sum_of_squares;

        sum_of_squares = (v.x * v.x) + (v.y * v.y) + (v.z * v.z);
        return sqrt(sum_of_squares);
}

tuple   normalize(tuple v)
{
        double  mag;
        tuple  result;

        mag = magnitude(v);   // find the length first
        result.x = v.x / mag; // divide each component by the length
        result.y = v.y / mag;
        result.z = v.z / mag;

        return result;
}

double  dot_product(tuple a, tuple b)
{
        double  dot;

        dot = (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
        return (dot);
}

tuple   cross(tuple a, tuple b)
{
        tuple   result;

        result.x = a.y * b.z - a.z * b.y;
        result.y = a.z * b.x - a.x * b.z;
        result.z = a.x * b.y - a.y * b.x;
        result.w = 0.0; // always a vector
        return result;
}