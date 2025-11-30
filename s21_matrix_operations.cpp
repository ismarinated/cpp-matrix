#include "s21_matrix_oop.h"

bool S21Matrix::EqMatrix(const S21Matrix &other) const {
  bool status = true;

  if (!IsSameSize(other)) throw range_error("Invalid matrixes sizes");

  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < cols_; j++)
      if (matrix_[i][j] != other(i, j)) status = false;

  return status;
}

void S21Matrix::SumMatrix(const S21Matrix &other) {
  if (!IsSameSize(other)) throw range_error("Invalid matrixes sizes");

  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < cols_; j++) matrix_[i][j] += other(i, j);
}

void S21Matrix::SubMatrix(const S21Matrix &other) {
  if (!IsSameSize(other)) throw range_error("Invalid matrixes sizes");

  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < cols_; j++) matrix_[i][j] -= other(i, j);
}

void S21Matrix::MulNumber(const double num) {
  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < cols_; j++) matrix_[i][j] *= num;
}

void S21Matrix::MulMatrix(const S21Matrix &other) {
  if (cols_ != other.rows_)
    throw range_error(
        "Columns of matrix are not equal to rows of other matrix");

  S21Matrix result(rows_, other.cols_);

  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < other.cols_; j++)
      for (int k = 0; k < cols_; k++)
        result(i, j) += matrix_[i][k] * other(k, j);

  *this = result;
}

S21Matrix S21Matrix::Transpose() {
  S21Matrix result(cols_, rows_);

  for (int i = 0; i < cols_; i++)
    for (int j = 0; j < rows_; j++) result(i, j) = matrix_[j][i];

  return result;
}

double S21Matrix::Determinant() {
  if (cols_ != rows_) throw range_error("Columns and rows are not equal");

  double result = 0;

  if (rows_ == 1)
    result = matrix_[0][0];
  else if (rows_ == 2)
    result = matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  else {
    for (int i = 0; i < cols_; i++) {
      S21Matrix minor_matrix(MinorMatrix(0, i));

      result += pow(-1, i) * matrix_[0][i] * minor_matrix.Determinant();
    }
  }

  return result;
}

S21Matrix S21Matrix::CalcComplements() {
  if (cols_ != rows_) throw range_error("Columns and rows are not equal");

  S21Matrix result(rows_, cols_);

  if (rows_ == 1)
    result(0, 0) = matrix_[0][0];
  else {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        S21Matrix minor_matrix = MinorMatrix(i, j);

        result(i, j) = pow(-1, i + j) * minor_matrix.Determinant();
      }
    }
  }

  return result;
}

S21Matrix S21Matrix::InverseMatrix() {
  double determinant = Determinant();

  if (determinant == 0) throw invalid_argument("Matrix has 0 determinant");

  S21Matrix result(rows_, cols_);

  if (rows_ == 1)
    result(0, 0) = (double)1 / matrix_[0][0];
  else {
    result = CalcComplements().Transpose();
    result.MulNumber((double)1 / determinant);
  }

  return result;
}