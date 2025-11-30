#include "s21_matrix_oop.h"

int S21Matrix::GetRows() const { return rows_; }

int S21Matrix::GetCols() const { return cols_; }

void S21Matrix::SetMatrix(const vector<vector<double>> &values) {
  for (int i = 0; i < rows_; ++i)
    for (int j = 0; j < cols_; ++j) matrix_[i][j] = values[i][j];
}

bool S21Matrix::IsSameSize(const S21Matrix &matrix) const {
  return (rows_ == matrix.rows_ && cols_ == matrix.cols_) ? true : false;
}

S21Matrix S21Matrix::MinorMatrix(const int row, const int col) {
  S21Matrix minor(rows_ - 1, cols_ - 1);

  int x = 0;
  int y = 0;

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      if (i != row && j != col) {
        minor(x, y) = matrix_[i][j];

        if (y < minor.cols_ - 1)
          y++;
        else if (y == minor.cols_ - 1) {
          y = 0;
          x++;
        }
      }
    }
  }

  return minor;
}