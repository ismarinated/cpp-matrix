#include "s21_matrix_oop.h"

S21Matrix S21Matrix::operator+(const S21Matrix &other) {
  S21Matrix result(*this);
  result.SumMatrix(other);

  return result;
}

S21Matrix S21Matrix::operator-(const S21Matrix &other) {
  S21Matrix result(*this);
  result.SubMatrix(other);

  return result;
}

S21Matrix S21Matrix::operator*(const double num) {
  S21Matrix result(*this);
  result.MulNumber(num);

  return result;
}

S21Matrix S21Matrix::operator*(const S21Matrix &other) {
  S21Matrix result(*this);
  result.MulMatrix(other);

  return result;
}

bool S21Matrix::operator==(const S21Matrix &other) const {
  return EqMatrix(other);
}

S21Matrix &S21Matrix::operator=(const S21Matrix &other) {
  if (this != &other) {
    if (matrix_) {
      for (int i = 0; i < rows_; i++) delete[] matrix_[i];
      delete[] matrix_;
    }

    rows_ = other.rows_;
    cols_ = other.cols_;

    matrix_ = new double *[rows_];
    for (int i = 0; i < rows_; i++) {
      matrix_[i] = new double[cols_];

      for (int j = 0; j < cols_; j++) matrix_[i][j] = other.matrix_[i][j];
    }
  }

  return *this;
}

S21Matrix &S21Matrix::operator+=(const S21Matrix &other) {
  SumMatrix(other);

  return (*this);
}

S21Matrix &S21Matrix::operator-=(const S21Matrix &other) {
  SubMatrix(other);

  return (*this);
}

S21Matrix &S21Matrix::operator*=(const double num) {
  MulNumber(num);

  return (*this);
}

S21Matrix &S21Matrix::operator*=(const S21Matrix &other) {
  MulMatrix(other);

  return (*this);
}

double &S21Matrix::operator()(int row, int col) {
  if (row < 0 || col < 0 || row >= rows_ || col >= cols_)
    throw out_of_range("Invalid matrix indexes");

  return matrix_[row][col];
}

const double &S21Matrix::operator()(int row, int col) const {
  if (row < 0 || col < 0 || row >= rows_ || col >= cols_)
    throw out_of_range("Invalid matrix indexes");

  return matrix_[row][col];
}