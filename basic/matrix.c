#include "minirt.h"

void ft_free_matrix(t_matrix *matrix)
{
    int i;

    i = 0;
    if(!matrix)
        return;
    if(matrix->array)
    {
        while(i < matrix->rows)
        {
            free(matrix->array[i]);
            i++;
        }
        free(matrix->array);
    }
    free(matrix);
}

t_matrix *all_matrix(t_matrix *matrix, int rows, int colums)
{
    int i;
    int j;

    i = 0;
    while(i < rows)
    {
        j = 0;
        matrix->array[i] = malloc(colums * sizeof(double));
        if (!matrix->array[i])
        {
            matrix->rows = i;
            ft_free_matrix(matrix);
            return NULL;
        }
        while(j < colums)
        {
            matrix->array[i][j] = 0.0;
            j++;
        }
        i++;
    }
    return (matrix);
}

t_matrix *create_matrix(int rows, int colums)
{
    t_matrix *matrix;

    matrix = malloc(sizeof(t_matrix));
    if (!matrix)
        return NULL;
    matrix->rows = rows;
    matrix->colums = colums;
    matrix->array = malloc(rows * sizeof(double *));
    if(!matrix->array)
    {
        free(matrix);
        return (NULL);
    }
    return(all_matrix(matrix,rows,colums));
}

int comparing_matrix(t_matrix *a, t_matrix *b)
{
    int i;
    int j;

    if(a->rows != b->rows || a->colums != b->colums)
        return 0;
    i = 0;
    while(i < a->rows )
    {
        j = 0;
        while (j < a->colums)
        {
            if (fabs(a->array[i][j] - b->array[i][j]) > EPSILON)
                return 0;
            j++;
        }
        i++;
    }
    return 1;
}

t_matrix *multiplying_matrix(t_matrix *a, t_matrix *b)
{
    t_matrix *result;
    int r;
    int c;
    int k;

    if(a->colums != b->rows)
        return NULL;
    result = create_matrix(a->rows, b->colums);
    if(!result)
        return (NULL);
    r = 0;
    while(r <a->rows)
    {
        c = 0;
        while(c < b->colums)
        {
            k = 0;
            while(k < a->colums)
            {
                result->array[r][c] += a->array[r][k] * b->array[k][c];
                k++;
            }
            c++;
        }
        r++;
    }
    return(result);

}

t_tuple multi_matrix_tuple(t_matrix m, t_tuple t)
{
    t_tuple res;

    res.x = m.array[0][0] * t.x + m.array[0][1] * t.y + m.array[0][2] * t.z + m.array[0][3] * t.w;
    res.y = m.array[1][0] * t.x + m.array[1][1] * t.y + m.array[1][2] * t.z + m.array[1][3] * t.w;
    res.z = m.array[2][0] * t.x + m.array[2][1] * t.y + m.array[2][2] * t.z + m.array[2][3] * t.w;
    res.w = m.array[3][0] * t.x + m.array[3][1] * t.y + m.array[3][2] * t.z + m.array[3][3] * t.w;
    return(res);
}

t_matrix *transposing_matrix(t_matrix *m)
{
    t_matrix *trans;
    int i;
    int j;

    j = 0;
    trans = create_matrix(m->colums, m->rows);
    if(!trans)
        return NULL;
    while (j < m->colums)
    {
        i = 0;
        while(i < m->rows)
        {
            trans->array[j][i] = m->array[i][j];
            i++;
        }
        j++;
    }
    return(trans);
}
// int main()
// {
//     t_matrix *a = create_matrix(2, 3);
//     t_matrix *b = create_matrix(3, 2);

//     // Fill matrix A
//     a->array[0][0] = 1; a->array[0][1] = 2; a->array[0][2] = 3;
//     a->array[1][0] = 4; a->array[1][1] = 5; a->array[1][2] = 6;

//     // Fill matrix B
//     b->array[0][0] = 7; b->array[0][1] = 8;
//     b->array[1][0] = 9; b->array[1][1] = 10;
//     b->array[2][0] = 11; b->array[2][1] = 12;

//     t_matrix *c = multiplying_matrix(a, b);

//     // Print result
//     for(int i = 0; i < c->rows; i++)
//     {
//         for(int j = 0; j < c->colums; j++)
//             printf("%f ", c->array[i][j]); // double → %f
//         printf("\n");
//     }

//     return 0;
// }

// int main()
// {
//     t_matrix *a = create_matrix(2, 3);

//     a->array[0][0] = 1; a->array[0][1] = 2; a->array[0][2] = 3;
//     a->array[1][0] = 4; a->array[1][1] = 5; a->array[1][2] = 6;

//     t_matrix *t = transposing_matrix(a);

//     printf("Original:\n");
//     int i = 0, j;
//     while (i < a->rows)
//     {
//         j = 0;
//         while (j < a->colums)
//         {
//             printf("%f ", a->array[i][j]);
//             j++;
//         }
//         printf("\n");
//         i++;
//     }

//     printf("Transposed:\n");
//     i = 0;
//     while (i < t->rows)
//     {
//         j = 0;
//         while (j < t->colums)
//         {
//             printf("%f ", t->array[i][j]);
//             j++;
//         }
//         printf("\n");
//         i++;
//     }

//     return 0;
// }

double determinat_matrix(t_matrix *m)
{
    double det;
    det = (m->array[0][0] * m->array[1][1] - m->array[0][1] * m->array[1][0]);
    return(det);
}

t_matrix  *Submatrice(t_matrix *m, int rows, int colums)
{
    int i;
    int j;
    int new_i;
    int new_j;
    t_matrix *a;

    a = create_matrix(m->rows - 1, m->colums - 1);
    if (!a)
        return (NULL);
    i = 0;
    new_i = 0;
    while(i < m->rows)
    {
        if(i != rows)
        {
            j = 0;
            new_j = 0;
            while(j < m->colums)
            {
                if(j != colums)
                {
                    a->array[new_i][new_j] = m->array[i][j];
                    new_j++;
                }
                j++;
            }
            new_i++;
        }
        i++;
    }
    return(a);
}

// int main()
// {
//     t_matrix *m = create_matrix(3,3);

//     m->array[0][0] = 1; m->array[0][1] = 2; m->array[0][2] = 3;
//     m->array[1][0] = 4; m->array[1][1] = 5; m->array[1][2] = 6;
//     m->array[2][0] = 7; m->array[2][1] = 8; m->array[2][2] = 9;

//     t_matrix *sub = Submatrice(m, 0, 0);

//     for(int i = 0; i < sub->rows; i++)
//     {
//         for(int j = 0; j < sub->colums; j++)
//             printf("%f ", sub->array[i][j]);
//         printf("\n");
//     }

//     return 0;
// }


double minor_matrix(t_matrix *m, int row, int column)
{
    t_matrix *submatrix;
    double determinant = 0.00;

    submatrix = Submatrice(m, row, column);
    if (!submatrix)
        return 0;

    if (submatrix->rows == 2 && submatrix->colums == 2)
        determinant = determinat_matrix(submatrix);
    else
        determinant = det_big_matrix(submatrix);
        // printf("\nthe matrix's rows and columns are different from 2\n");
    return determinant;
    free(submatrix);
}

// int main() {
//     t_matrix *m;
//     double result;

//     m = create_matrix(3, 3);
//     if (!m) {
//         printf("Failed to create matrix\n");
//         return 1;
//     }

//     m->array[0][0] = 3;  m->array[0][1] = 5;  m->array[0][2] = 0;
//     m->array[1][0] = 2;  m->array[1][1] = -1; m->array[1][2] = -7;
//     m->array[2][0] = 6;  m->array[2][1] = -1; m->array[2][2] = 5;

//     result = minor_matrix(m, 1, 0);
//     printf("Minor of element at row 1, column 0: %f\n", result);
//     return 0;
// }

double ft_cofactor(t_matrix *m, int row, int column)
{
    double res;
    double cof;
    res = minor_matrix(m, row, column);
    if ((row + column) % 2 == 0)
        cof = res;
    else
        cof = -res;
    return(cof);
}

double det_big_matrix(t_matrix *m)
{
    int col;
    double determinant;
    determinant = 0;
    col = 0;
    if (m->rows ==2 && m->colums == 2)
        return(determinat_matrix(m));
    // if (i < m->rows)
    while(col < m->colums)
    {
        determinant +=(m->array[0][col] * ft_cofactor(m, 0 ,col));
        col++; 
    }
    return (determinant);
}

t_matrix *inverse(t_matrix *m)
{
    int i;
    int j;
    double cofactor;
    double determinant;
    t_matrix *inverse;

    determinant = det_big_matrix(m);
    if (determinant == 0)
        return (NULL);
    i = 0;
    inverse = create_matrix(m->rows, m->colums);
    if(!inverse)
        return(NULL);
    while(i < m->rows)
    {
        j = 0;
        while (j < m->colums)
        {
            cofactor = ft_cofactor(m,i, j);
            inverse->array[j][i] = (cofactor / determinant);
            j++;
        }
        i++;
    }
    return(inverse);
}

// int main(void)
// {
//     t_matrix *A;
//     t_matrix *B;
//     int i, j;

//     A = create_matrix(4, 4);

//     // fill A with values
//     double values[4][4] = {
//         {-5, 2, 6, -8},
//         {1, -5, 1, 8},
//         {7, 7, -6, -7},
//         {1, -3, 7, 4}
//     };

//     for (i = 0; i < 4; i++)
//         for (j = 0; j < 4; j++)
//             A->array[i][j] = values[i][j];

//     B = inverse(A);

//     if (!B)
//     {
//         printf("Matrix is not invertible!\n");
//         ft_free_matrix(A);
//         return 1;
//     }

//     printf("Inverse of A:\n");
//     for (i = 0; i < B->rows; i++)
//     {
//         for (j = 0; j < B->colums; j++)
//             printf("%8.5f ", B->array[i][j]);
//         printf("\n");
//     }

//     ft_free_matrix(A);
//     ft_free_matrix(B);

//     return 0;
// }
