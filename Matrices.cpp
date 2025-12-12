#include "Matrices.h"

namespace Matrices
{

    Matrix::Matrix(int _rows, int _cols)
    {
        rows = _rows;
        cols = _cols;

        a.resize(rows, vector<double>(cols, 0.0));
    }

    Matrix operator+(const Matrix& a, const Matrix& b)
    {
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols())   throw runtime_error("...error");

        Matrix result(a.getRows(), a.getCols());

        for (int i = 0; i < a.getRows(); i++)
            for (int j = 0; j < a.getCols(); j++)
                result(i, j) = a(i, j) + b(i, j);

        return result;
    }

    Matrix operator*(const Matrix& a, const Matrix& b)
    {
        if (a.getCols() != b.getRows())
            throw runtime_error("...error");

        Matrix result(a.getRows(), b.getCols());

        for (int i = 0; i < result.getRows(); i++)
            for (int j = 0; j < result.getCols(); j++)
                for (int k = 0; k < a.getCols(); k++)
                    result(i, j) += a(i, k) * b(k, j);

        return result;
    }

    bool operator==(const Matrix& a, const Matrix& b)
    {
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols())   return false;

        for (int i = 0; i < a.getRows(); i++)
            for (int j = 0; j < a.getCols(); j++)
                if (abs(a(i, j) - b(i, j)) > 0.001)
                    return false;

        return true;
    }

    bool operator!=(const Matrix& a, const Matrix& b)   { return !(a == b); }

    ostream& operator<<(ostream& os, const Matrix& m)
    {
        for (int i = 0; i < m.getRows(); i++)
        {
            for (int j = 0; j < m.getCols(); j++)
            {
                os << m(i, j);
                if (j < m.getCols() - 1)
                    os << " ";
            }
            if (i < m.getRows() - 1)    os << endl;
        }
        return os;
    }

    RotationMatrix::RotationMatrix(double theta) : Matrix(2, 2)
    {
        double c = cos(theta);
        double s = sin(theta);

        a[0][0] =  c;
        a[0][1] = -s;
        a[1][0] =  s;
        a[1][1] =  c;
    }

    ScalingMatrix::ScalingMatrix(double scale) : Matrix(2, 2)
    {
        a[0][0] = scale;
        a[0][1] = 0;
        a[1][0] = 0;
        a[1][1] = scale;
    }

    TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols) : Matrix(2, nCols)
    {
        for (int i = 0; i < nCols; i++)
        {
            a[0][i] = xShift;
            a[1][i] = yShift;
        }
    }
}
