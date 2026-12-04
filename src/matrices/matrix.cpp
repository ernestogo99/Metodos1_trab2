
#include "matrix.h"

using namespace std;


Matrix::Matrix(size_t rows, size_t columns, double initialValue)
    : rowCount(rows), columnCount(columns) {

    if (rows == 0 || columns == 0) {
        throw invalid_argument(
            "A matriz deve possuir pelo menos uma linha e uma coluna."
        );
    }

    elements = vector<vector<double>>(
        rows,
        vector<double>(columns, initialValue)
    );
}


Matrix::Matrix(const vector<vector<double>>& values) {
    if (values.empty() || values[0].empty()) {
        throw invalid_argument(
            "A matriz nao pode ser vazia."
        );
    }

    rowCount = values.size();
    columnCount = values[0].size();

    for (const auto& row : values) {
        if (row.size() != columnCount) {
            throw invalid_argument(
                "Todas as linhas devem possuir a mesma quantidade de colunas."
            );
        }
    }

    elements = values;
}


size_t Matrix::getRowCount() const {
    return rowCount;
}


size_t Matrix::getColumnCount() const {
    return columnCount;
}

bool Matrix::isSquare() const {
    return rowCount == columnCount;
}

double Matrix::getElement(size_t row, size_t column) const {
    if (row >= rowCount || column >= columnCount) {
        throw out_of_range(
            "Indice fora dos limites da matriz."
        );
    }

    return elements[row][column];
}


void Matrix::setElement(size_t row, size_t column, double value) {
    if (row >= rowCount || column >= columnCount) {
        throw out_of_range(
            "Indice fora dos limites da matriz."
        );
    }

    elements[row][column] = value;
}

Matrix Matrix::multiply(const Matrix& other) const {
    if (columnCount != other.rowCount) {
        throw invalid_argument(
            "Dimensoes incompativeis para multiplicacao de matrizes."
        );
    }

    Matrix result(rowCount, other.columnCount);

    for (size_t i = 0; i < rowCount; i++) {
        for (size_t j = 0; j < other.columnCount; j++) {
            double sum = 0.0;

            for (size_t k = 0; k < columnCount; k++) {
                sum += elements[i][k] * other.elements[k][j];
            }

            result.elements[i][j] = sum;
        }
    }

    return result;
}


vector<double> Matrix::multiply(
    const vector<double>& values
) const {

    if (columnCount != values.size()) {
        throw invalid_argument(
            "Dimensoes incompativeis para multiplicacao matriz-vetor."
        );
    }

    vector<double> result(rowCount, 0.0);

    for (size_t i = 0; i < rowCount; i++) {
        for (size_t j = 0; j < columnCount; j++) {
            result[i] += elements[i][j] * values[j];
        }
    }

    return result;
}
