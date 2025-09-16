#include "minirt.h"

t_tuple point(double x, double y, double z, double w)
{
    t_tuple p;
    p.x = x;
    p.y = y;
    p.z = z;
    p.w = w;
    return (p);
}

t_tuple vector(double x, double y, double z, double w)
{
    t_tuple v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return (v);
}

t_tuple substract(t_tuple a, t_tuple b)
{
    t_tuple res;

    res.x = a.x - b.x;
    res.y = a.y - b.y;
    res.w = a.w - b.w;
    return (res);
}

t_tuple comparison(double x, double y, double z)
{
    t_tuple c;
    t_tuple a;
    t_tuple b;

    a.x = x;
    a.y = y;
    a.z = z;
    // a.w = 02.0;
    b.x = y;
    b.y = x;
    b.z = z;
    // b.w = 01.0;    
    c = substract(a, b);
    if (c.x < 0.0001 && c.y < 0.00001 && c.z < 0.00001)
        return(c);
    else
    {
        printf("\n-------------------ok");
        printf("\nc = %.1f, %.1f, %.1f ", c.x, c.y, c.z);
        return(c);
    }
        
}

t_tuple addition(t_tuple a, t_tuple b)
{
    t_tuple sum;

    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    sum.w = a.w + b.w;
    return(sum);
}

// int main()
// {
//     t_tuple a;
//     t_tuple b;
//     t_tuple sum;

//     a = point(2,3,4,1);
//     b = vector(1,1,1,0);

//     sum = addition(a,b);
//     printf("\nsum = %.1f, %.1f, %.1f\n", sum.x, sum.y, sum.z);
//     if (sum.w == 0)
//         printf("\n the result is a vector\n");
//     if (sum.w == 1)
//         printf("\n the result is point\n");
//     else
//         printf("\n the result is not point and not a vector\n");
//     return(0);
// }

t_tuple substracting(t_tuple a, t_tuple b)
{
    t_tuple sum;

    sum.x = a.x - b.x;
    sum.y = a.y - b.y;
    sum.z = a.z - b.z;
    sum.w = a.w - b.w;
    return(sum);
}

// int main()
// {
//     t_tuple a;
//     t_tuple b;
//     t_tuple subst;

//     a = point(2,3,4,1);
//     b = vector(1,1,1,0);

//     subst = substracting(a,b);
//     printf("\nsubst = %.1f, %.1f, %.1f, %.1f\n", subst.x, subst.y, subst.z, subst.w);
//     if (subst.w == 0)
//         printf("\n the result is a vector\n");
//     if (subst.w == 1)
//         printf("\n the result is point\n");
//     else
//         printf("\n the result is not point and not a vector\n");
//     return(0);
// }

t_tuple negating(t_tuple a)
{
    t_tuple sum;

    sum.x = 0.0 - a.x;
    sum.y = 0.0 - a.y;
    sum.z = 0.0 - a.z;
    sum.w = 0.0 - a.w;
    return(sum);
}

// int main()
// {
//     t_tuple a;
//     t_tuple neg;

//     a = point(2,3,4,0);

//     neg = negating(a);
//     printf("\nneg = %.1f, %.1f, %.1f, %.1f\n", neg.x, neg.y, neg.z, neg.w);
//     if (neg.w == 0)
//         printf("\n the result is a vector\n");
//     else if (neg.w == 1)
//         printf("\n the result is point\n");
//     else
//         printf("\n the result is not point and not a vector\n");
//     return(0);
// }

t_tuple multiplication(t_tuple a , double b)
{
    t_tuple sum;

    sum.x = b * a.x;
    sum.y = b * a.y;
    sum.z = b * a.z;
    sum.w = b * a.w;
    return(sum);
}

t_tuple division(t_tuple a , double b)
{
    t_tuple div;

    if (b == 0)
    {
        printf("\ndivision by zero!!!\n");
        return(a);
    }
    div.x = a.x / b;
    div.y = a.y / b;
    div.z = a.z / b;
    div.w = a.w / b;
    return(div);
}

// int main()
// {
//     t_tuple a;
//     double b;
//     t_tuple mul;

//     a = vector(2,3,4,0);
//     b = 2;

//     mul = division(a, b);
//     printf("\nmul = %.1f, %.1f, %.1f, %.1f\n", mul.x, mul.y, mul.z, mul.w);
//     if (mul.w == 0)
//         printf("\n the result is a vector\n");
//     else if (mul.w == 1)
//         printf("\n the result is point\n");
//     else
//         printf("\n the result is not point and not a vector\n");
//     return(0);
// }

double magnitude(t_tuple a)
{
    double res;

    res = sqrt((a.x * a.x)+(a.y *a.y)+(a.z * a.z));
    return(res);
}

t_tuple  Normalization(t_tuple a)
{
    double res;
    t_tuple norm;

    res = magnitude(a);
    if (res == 0)
    {
        printf("\ndivision by zero!!!!!\n");
        return(a);
    }
    norm.x = a.x / res;
    norm.y = a.y / res;
    norm.z = a.z / res;
    norm.w = a.w / res;
    return(norm);
}

// int main()
// {
//     t_tuple a;
//     t_tuple norme;
//     double b;

//     a = vector(10,-1,10,0);
//     b = magnitude(a);
//     norme = Normalization(a);
//     printf("\nres =%.1f\n", b);
//     printf("\nnorme = %.1f, %.1f, %.1f, %.1f\n", norme.x, norme.y, norme.z, norme.w);
//     return(0);
// }

double dot_product(t_tuple a, t_tuple b)
{
    double result;

    result = (a.x*b.x) + (a.y*b.y) + (a.z*b.z) + (a.w*b.w);
    return(result);
}


t_tuple cross_product(t_tuple a, t_tuple b)
{
    t_tuple result;

    result = vector(a.y * b.z - a.z * b.y,
    a.z * b.x - a.x * b.z,
    a.x * b.y - a.y * b.x, 0);
    return(result);
}
// int main()
// {
//     t_tuple a;
//     t_tuple b;
//     t_tuple cross;
//     double res;

//     a = vector(1.5,1,1,0);
//     b = vector(2,2,2,0);
//     res = dot_product(a,b);
//     cross = cross_product(a,b);
//     printf("\ndot_product = %.1f\n", res);
//     printf("\ncross_product = %.1f,%.1f,%.1f \n", cross.x, cross.y, cross.z);

// }

projectile tick(env envi, projectile proj)
{
    projectile new_proj;
    new_proj.position = addition(proj.position , proj.velocity);
    new_proj.velocity = addition(addition(proj.velocity, envi.gravity), envi.wind);
    return new_proj;
}

// int main() {
//     projectile p = { point(0, 1, 0,1), Normalization(vector(1, 1, 0,0)) };
    
//     env e = { vector(0, -0.1, 0,0), vector(-0.01, 0, 0,0) };
    
//     int tick_count = 0;
    
//     printf("Projectile simulation:\n");
    
//     while (p.position.y > 0) {
//         printf("Tick %d: position = (%.2f, %.2f, %.2f)\n",
//                tick_count, p.position.x, p.position.y, p.position.z);
//         p = tick(e, p);
//         tick_count++;
//     }
    
//     printf("Projectile hit the ground after %d ticks.\n", tick_count);
    
//     return 0;
// }
