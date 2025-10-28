#include "../header.h"

// t_matrix        create_matrix(int rows, int colums)
// {
//                 int     i;
//                 int     j;
//                 t_matrix        matrix;

//                 matrix.rows = rows;
//                 matrix.colums = colums;
//                 // Safety check: only allow up to 4x4
//                 if (rows > 4 || colums > 4 || rows < 1 || colums < 1) {
//                         matrix.valid = false;
//                         // Optionally, zero out the matrix
//                         for (i = 0; i < 4; i++) {
//                                 for (j = 0; j < 4; j++) {
//                                         matrix.array[i][j] = 0.0;
//                                 }
//                         }
//                         return matrix;
//                 }
//                 matrix.valid = true;
//                 for (i = 0; i < rows; i++) {
//                         for (j = 0; j < colums; j++) {
//                                 matrix.array[i][j] = 0.0;
//                         }
//                 }
//                 return (matrix);
// }

void	fill_matrix_zero(t_matrix *matrix, int rows, int colums)
{
	int	i;
	int	j;

	i = 0;
	while (i < rows)
	{
		j = 0;
		while (j < colums)
		{
			matrix->array[i][j] = 0.0;
			j++;
		}
		i++;
	}
}

t_matrix	create_matrix(int rows, int colums)
{
	t_matrix	matrix;

	matrix.rows = rows;
	matrix.colums = colums;
	if (rows > 4 || colums > 4 || rows < 1 || colums < 1)
	{
		matrix.valid = false;
		fill_matrix_zero(&matrix, 4, 4);
		return (matrix);
	}
	matrix.valid = true;
	fill_matrix_zero(&matrix, rows, colums);
	return (matrix);
}

bool    comparing_matrix(t_matrix a, t_matrix b)
{
        int     i;
        int     j;

        if(a.rows != b.rows || a.colums != b.colums)
            return (false);
        i = 0;
        while(i < a.rows)
        {
                j = 0;
                while(j < a.colums)
                {
                        if(scalars_equal(a.array[i][j], b.array[i][j]))
                                j++;
                        else
                                return (false);
                }
                i++;
        }
        return (true);
}

double  c_scalar(t_matrix a, t_matrix b, int i, int j)
{
        int     k;
        double     sum;

        sum = 0;
        k = 0;
        while(k < b.colums)
        {
                sum += (a.array[i][k] * b.array[k][j]);
                k++;
        }
        return (sum);
}

t_matrix  multiplying_matrix(t_matrix a, t_matrix b)
{
        t_matrix  c;
        int     i;
        int     j;

        c = create_matrix(a.rows, b.colums);
        if(a.colums != b.rows)
        {
                c.valid = false;
                return (c);
        }
        i = 0;
        j = 0;
        while(i < a.rows)
        {
                j = 0;
                while(j < b.colums)
                {
                       c.array[i][j] = c_scalar(a, b, i, j);
                       j++;
                }
                i++;
        }
        return (c);
}

t_tuple multi_matrix_tuple(t_matrix m, t_tuple t)
{
        t_tuple res;

        res.x = (m.array[0][0] * t.x + m.array[0][1]
                * t.y + m.array[0][2] * t.z + m.array[0][3] * t.w);
        res.y = (m.array[1][0] * t.x + m.array[1][1]
                * t.y + m.array[1][2] * t.z + m.array[1][3] * t.w);
        res.z = (m.array[2][0] * t.x + m.array[2][1]
                * t.y + m.array[2][2] * t.z + m.array[2][3] * t.w);
        res.w = (m.array[3][0] * t.x + m.array[3][1]
                * t.y + m.array[3][2] * t.z + m.array[3][3] * t.w);
    return(res);
}

t_matrix        transposing_matrix(t_matrix m)
{
        t_matrix        trans;
        int     i;
        int     j;

        j = 0;
        trans = create_matrix(m.colums, m.rows);
        while (j < m.colums)
        {
            i = 0;
            while(i < m.rows)
            {
                trans.array[j][i] = m.array[i][j];
                i++;
            }
            j++;
        }
        return(trans);
}

double  determinat_2x2(t_matrix m)
{
        double  det;

        det = (m.array[0][0] * m.array[1][1] - m.array[0][1] * m.array[1][0]);
        return(det);
}

//⚠️I changed the name here!!!
// t_matrix  *Submatrice(t_matrix *m, int rows, int colums)
// t_matrix  submatrix(t_matrix a, int row, int cols)
// {
//                 t_matrix  s;
//                 int     i;
//                 int     j;
//                 int     k;
//                 int     m;

//                 // Safety check: only allow up to 4x4
//                 if (a.rows > 4 || a.colums > 4 || a.rows < 2 || a.colums < 2) {
//                         s = create_matrix(1, 1); // dummy
//                         s.valid = false;
//                         return s;
//                 }
//                 s = create_matrix(a.rows - 1, a.colums - 1);
//                 if (!s.valid) {
//                         return s;
//                 }
//                 i = 0;
//                 k = 0;
//                 while(i < a.rows && k < 4) {
//                         j = 0;
//                         m = 0;
//                         while(j < a.colums && m < 4) {
//                                 if(i != row && j != cols) {
//                                         s.array[k][m] = a.array[i][j];
//                                         m++;
//                                 }
//                                 j++;
//                         }
//                         if(i != row) {
//                                 k++;
//                         }
//                         i++;
//                 }
//                 return (s);
// }

t_matrix	init_submatrix(t_matrix a)
{
	t_matrix	s;

	if (a.rows > 4 || a.colums > 4 || a.rows < 2 || a.colums < 2)
	{
		s = create_matrix(1, 1);
		s.valid = false;
		return (s);
	}
	s = create_matrix(a.rows - 1, a.colums - 1);
	if (!s.valid)
		return (s);
	return (s);
}

t_matrix	submatrix(t_matrix a, int row, int col)
{
	t_matrix	s;
	int			i;
	int			j;
	int			si;
	int			sj;

	s = init_submatrix(a);
	if (!s.valid)
		return (s);
	si = 0;
	i = -1;
	while (++i < a.rows)
	{
		if (i == row)
			continue ;
		sj = 0;
		j = -1;
		while (++j < a.colums)
			if (j != col)
				s.array[si][sj++] = a.array[i][j];
		si++;
	}
	return (s);
}


double minor_matrix(t_matrix m, int row, int column)
{
        t_matrix    s;
        double      determinant;

        determinant = 0.0;
        s = submatrix(m, row, column);
        if (!s.valid)
            return 0;
        if (s.rows == 2 && s.colums == 2)
            determinant = determinat_2x2(s);
        else
            determinant = det_big_matrix(s);
        return determinant;
}


double  cofactor(t_matrix m, int row, int column)
{
        double  res;
        double  cof;

        res = minor_matrix(m, row, column);
        if ((row + column) % 2 == 0)
            cof = res;
        else
            cof = -res;
        return(cof);
}

double det_big_matrix(t_matrix m)
{
    int     i;
    double  det;

    if (!m.valid || m.rows != m.colums)
        return (0.0);

    if (m.rows == 2 && m.colums == 2)
        return (determinat_2x2(m));

    i = 0;
    det = 0;
    while (i < m.colums)
    {
        det += (m.array[0][i] * cofactor(m, 0, i));
        i++;
    }
    return (det);
}


// t_matrix  inverse(t_matrix a)
// {
//         t_matrix  b;
//         int     i;
//         int     j;
//         double  c;
//         double  det;

//         b.valid = true;
//         det = det_big_matrix(a);
//         b = create_matrix(a.rows, a.colums);
//         if(scalars_equal(det, 0.0))
//         {
//                 b.valid = false;
//                 return (b);
//         }
//         i = 0;
//         while(i < a.rows)
//         {
//                 j = 0;
//                 while(j < a.colums)
//                 {
//                         c = cofactor(a, i, j);
//                         b.array[j][i] = (c / det);
//                         j++;
//                 }
//                 i++;
//         }
//         return (b);
// }
t_matrix	init_inverse_matrix(t_matrix a, double *det)
{
	t_matrix	b;

	b.valid = true;
	*det = det_big_matrix(a);
	b = create_matrix(a.rows, a.colums);
	if (scalars_equal(*det, 0.0))
	{
		b.valid = false;
		return (b);
	}
	return (b);
}

t_matrix	inverse(t_matrix a)
{
	t_matrix	b;
	double		c;
	double		det;
	int			i;
	int			j;

	b = init_inverse_matrix(a, &det);
	if (!b.valid)
		return (b);
	i = 0;
	while (i < a.rows)
	{
		j = 0;
		while (j < a.colums)
		{
			c = cofactor(a, i, j);
			b.array[j][i] = (c / det);
			j++;
		}
		i++;
	}
	return (b);
}


t_matrix  identity_matrix(void)
{
        t_matrix        m;

        m = create_matrix(4, 4);
        m.array[0][0] = 1.0;
        m.array[1][1] = 1.0;
        m.array[2][2] = 1.0;
        m.array[3][3] = 1.0;
        return (m);
}
