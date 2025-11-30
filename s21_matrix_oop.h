#ifndef S21_MATRIX_OOP_HPP
#define S21_MATRIX_OOP_HPP

using namespace std;

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

class S21Matrix {
 private:
  int rows_ = 0;
  int cols_ = 0;
  double **matrix_ = nullptr;

  bool IsSameSize(const S21Matrix &matrix) const;
  S21Matrix MinorMatrix(const int row, const int col);

 public:
  S21Matrix();
  S21Matrix(int rows, int cols);
  S21Matrix(const S21Matrix &other);
  S21Matrix(S21Matrix &&other);
  ~S21Matrix();

  int GetRows() const;
  int GetCols() const;
  void SetMatrix(const vector<vector<double>> &values);

  bool EqMatrix(const S21Matrix &other) const;
  void SumMatrix(const S21Matrix &other);
  void SubMatrix(const S21Matrix &other);
  void MulNumber(const double num);
  void MulMatrix(const S21Matrix &other);
  S21Matrix Transpose();
  double Determinant();
  S21Matrix CalcComplements();
  S21Matrix InverseMatrix();

  S21Matrix operator+(const S21Matrix &other);
  S21Matrix operator-(const S21Matrix &other);
  S21Matrix operator*(const double num);
  S21Matrix operator*(const S21Matrix &other);
  bool operator==(const S21Matrix &other) const;
  S21Matrix &operator=(const S21Matrix &other);
  S21Matrix &operator+=(const S21Matrix &other);
  S21Matrix &operator-=(const S21Matrix &other);
  S21Matrix &operator*=(const S21Matrix &other);
  S21Matrix &operator*=(const double num);
  double &operator()(int row, int col);
  const double &operator()(int row, int col) const;
};

#endif