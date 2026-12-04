
#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <stdexcept>
#include <cstddef>

using namespace std;

class Matrix {
private:
    vector<vector<double>> elements;
    size_t rowCount;
    size_t columnCount;

public:
  
    Matrix(size_t rows, size_t columns, double initialValue = 0.0);
    explicit Matrix(const vector<vector<double>>& values);


    size_t getRowCount() const;
    size_t getColumnCount() const;


    bool isSquare() const;


    double getElement(size_t row, size_t column) const;
    void setElement(size_t row, size_t column, double value);


    Matrix multiply(const Matrix& other) const;
    vector<double> multiply(const vector<double>& vector) const;
};

#endif
