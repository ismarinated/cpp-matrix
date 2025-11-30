#include "main_test.h"

TEST(CreateMatrix, Default) {
  S21Matrix m;

  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_EQ(m.GetCols(), 2);
}

TEST(CreateMatrix, Valid) {
  S21Matrix m(3, 3);

  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_EQ(m.GetCols(), 3);
}

TEST(CreateMatrix, Invalid) {
  EXPECT_THROW(S21Matrix m(0, 0), invalid_argument);
}

TEST(CreateMatrix, CopyConstructor) {
  S21Matrix m1(2, 2);
  S21Matrix m2(m1);

  EXPECT_EQ(m1.GetRows(), m2.GetRows());
  EXPECT_EQ(m1.GetCols(), m2.GetCols());
}

TEST(CreateMatrix, MoveConstructor) {
  S21Matrix m1(2, 2);

  int r = m1.GetRows();
  int c = m1.GetCols();

  S21Matrix m2 = std::move(m1);

  EXPECT_EQ(r, m2.GetRows());
  EXPECT_EQ(c, m2.GetCols());
  EXPECT_EQ(m1.GetRows(), 0);
  EXPECT_EQ(m1.GetCols(), 0);
}

TEST(EqMatrix, Equal) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  EXPECT_TRUE(m1.EqMatrix(m2));
}

TEST(EqMatrix, UnEqual) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 3, 3}});

  EXPECT_FALSE(m1.EqMatrix(m2));
}

TEST(EqMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1.EqMatrix(m2), range_error);
}

TEST(SumMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  m1.SumMatrix(m2);
  m2.SetMatrix({{2, 4, 6}});

  EXPECT_TRUE(m1.EqMatrix(m2));
}

TEST(SumMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1.SumMatrix(m2), range_error);
}

TEST(SubMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  m1.SubMatrix(m2);
  m2.SetMatrix({{0, 0, 0}});

  EXPECT_TRUE(m1.EqMatrix(m2));
}

TEST(SubMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1.SubMatrix(m2), range_error);
}

TEST(MulNumber, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});
  m1.MulNumber(3);

  S21Matrix m2(1, 3);
  m2.SetMatrix({{3, 6, 9}});

  EXPECT_TRUE(m1.EqMatrix(m2));
}

TEST(MulMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(3, 1);
  m2.SetMatrix({{1}, {2}, {3}});

  m1.MulMatrix(m2);

  S21Matrix res(1, 1);
  res.SetMatrix({{14}});

  EXPECT_TRUE(m1.EqMatrix(res));
}

TEST(MulMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  EXPECT_THROW(m1.MulMatrix(m2), range_error);
}

TEST(TransposeMatrix, ValidRectangle) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});
  m1 = m1.Transpose();

  S21Matrix res(3, 1);
  res.SetMatrix({{1}, {2}, {3}});

  EXPECT_TRUE(m1.EqMatrix(res));
}

TEST(TransposeMatrix, ValidSquare) {
  S21Matrix m1(3, 3);
  m1.SetMatrix({{1, 2, 3}, {1, 2, 3}, {1, 2, 3}});
  m1 = m1.Transpose();

  S21Matrix res(3, 3);
  res.SetMatrix({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});

  EXPECT_TRUE(m1.EqMatrix(res));
}

TEST(Determinant, OneByOne) {
  S21Matrix m1(1, 1);
  m1.SetMatrix({{1}});

  double res = m1.Determinant();

  EXPECT_EQ(res, 1);
}

TEST(Determinant, TwoByTwo) {
  S21Matrix m1(2, 2);
  m1.SetMatrix({{1, 2}, {3, 4}});

  double res = m1.Determinant();

  EXPECT_EQ(res, -2);
}

TEST(Determinant, ThreeByThree) {
  S21Matrix m1(3, 3);
  m1.SetMatrix({{1, 4, 2}, {0, 0, 0}, {3, 9, 8}});

  double res = m1.Determinant();

  EXPECT_EQ(res, 0);
}

TEST(Determinant, RectangularMatrix) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  EXPECT_THROW(m1.Determinant(), range_error);
}

TEST(CalcComplements, TwoByTwo) {
  S21Matrix m1(2, 2);
  m1.SetMatrix({{1, 2}, {3, 4}});

  S21Matrix res(m1.CalcComplements());

  S21Matrix m2(2, 2);
  m2.SetMatrix({{4, -3}, {-2, 1}});

  EXPECT_TRUE(res.EqMatrix(m2));
}

TEST(CalcComplements, OneByOne) {
  S21Matrix m1(1, 1);
  m1.SetMatrix({{1}});

  S21Matrix res(m1.CalcComplements());

  S21Matrix m2(1, 1);
  m2.SetMatrix({{1}});

  EXPECT_TRUE(res.EqMatrix(m2));
}

TEST(CalcComplements, RectangularMatrix) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  EXPECT_THROW(m1.CalcComplements(), range_error);
}

TEST(InverseMatrix, OneByOne) {
  S21Matrix m1(1, 1);
  m1.SetMatrix({{2}});

  S21Matrix res(m1.InverseMatrix());

  S21Matrix m2(1, 1);
  m2.SetMatrix({{0.5}});

  EXPECT_TRUE(res.EqMatrix(m2));
}

TEST(InverseMatrix, ThreeByThree) {
  S21Matrix m1(3, 3);
  m1.SetMatrix({{2, 5, 7}, {6, 3, 4}, {5, -2, -3}});

  S21Matrix res(m1.InverseMatrix());

  S21Matrix m2(3, 3);
  m2.SetMatrix({{(double)1, (double)-1, (double)1},
                {(double)-38, (double)41, (double)-34},
                {(double)27, (double)-29, (double)24}});

  EXPECT_TRUE(res.EqMatrix(m2));
}

TEST(InverseMatrix, ZeroDeterminant) {
  S21Matrix m1(1, 1);
  m1.SetMatrix({{0}});

  EXPECT_THROW(m1.InverseMatrix(), invalid_argument);
}

TEST(InverseMatrix, RectangularMatrix) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  EXPECT_THROW(m1.InverseMatrix(), range_error);
}

TEST(OperatorEqMatrix, Equal) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  EXPECT_TRUE(m1 == m2);
}

TEST(OperatorEqMatrix, UnEqual) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 3, 3}});

  EXPECT_FALSE(m1 == m2);
}

TEST(OperatorEqMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1 == m2, range_error);
}

TEST(OperatorSumMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  S21Matrix res(1, 3);
  res.SetMatrix({{2, 4, 6}});

  EXPECT_TRUE(res.EqMatrix(m1 + m2));
}

TEST(OperatorSumMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1 + m2, range_error);
}

TEST(OperatorSubMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  S21Matrix res(1, 3);
  res.SetMatrix({{0, 0, 0}});

  EXPECT_TRUE(res.EqMatrix(m1 - m2));
}

TEST(OperatorSubMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1 - m2, range_error);
}

TEST(OperatorMulNumber, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix res(1, 3);
  res.SetMatrix({{3, 6, 9}});

  EXPECT_TRUE(res.EqMatrix(m1 * 3));
}

TEST(OperatorMulMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(3, 1);
  m2.SetMatrix({{1}, {2}, {3}});

  S21Matrix res(1, 1);
  res.SetMatrix({{14}});

  EXPECT_TRUE(res.EqMatrix(m1 * m2));
}

TEST(OperatorMulMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  EXPECT_THROW(m1 * m2, range_error);
}

TEST(OperatorSumEqMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  S21Matrix res(1, 3);
  res.SetMatrix({{2, 4, 6}});

  EXPECT_TRUE(res.EqMatrix(m1 += m2));
}

TEST(OperatorSumEqMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1 += m2, range_error);
}

TEST(OperatorSubEqMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  S21Matrix res(1, 3);
  res.SetMatrix({{0, 0, 0}});

  EXPECT_TRUE(res.EqMatrix(m1 -= m2));
}

TEST(OperatorSubEqMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 2);
  m2.SetMatrix({{1, 2}});

  EXPECT_THROW(m1 -= m2, range_error);
}

TEST(OperatorMulEqNumber, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix res(1, 3);
  res.SetMatrix({{3, 6, 9}});

  EXPECT_TRUE(res.EqMatrix(m1 *= 3));
}

TEST(OperatorMulEqMatrix, Valid) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(3, 1);
  m2.SetMatrix({{1}, {2}, {3}});

  S21Matrix res(1, 1);
  res.SetMatrix({{14}});

  EXPECT_TRUE(res.EqMatrix(m1 *= m2));
}

TEST(OperatorMulEqMatrix, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  S21Matrix m2(1, 3);
  m2.SetMatrix({{1, 2, 3}});

  EXPECT_THROW(m1 *= m2, range_error);
}

TEST(OperatorIdByIndex, Throw) {
  S21Matrix m1(1, 3);
  m1.SetMatrix({{1, 2, 3}});

  EXPECT_THROW(m1(0, 4), out_of_range);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}