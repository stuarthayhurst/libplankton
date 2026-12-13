#ifndef MATRIXTESTTEMPLATES
#define MATRIXTESTTEMPLATES

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string_view>

#include <plankton/plankton.hpp>

#include "../support.hpp"
#include "../utils/utils.hpp"

namespace templates {
  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testData() {
    plankton::Mat<T, cols, rows> aMat = {{0}};

    if ((void*)plankton::data(aMat) != (void*)&aMat) {
      tests::utils::error << "Data pointer has a different address to the matrix" << std::endl;
      tests::utils::normal << "  Result:   " << (void*)plankton::data(aMat) \
                           << "\n  Expected: " << (void*)&aMat << std::endl;
      return false;
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testEqual() {
    plankton::Mat<T, cols, rows> aMat = {{0}};
    plankton::Mat<T, cols, rows> bMat = {{0}};
    randomFillMatrix(aMat);

    //Set bMat to aMat
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        bMat[col][row] = aMat[col][row];
      }
    }

    //Check plankton::equal() on equal matrices
    if (!plankton::equal(aMat, bMat)) {
      tests::utils::error << "Equal matrix comparison failed" << std::endl;
      tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                           << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                           << std::endl;
      return false;
    }

    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        //Safely guarantee a modification to bMat
        uintmax_t tmp = 0;
        std::memcpy(&tmp, &bMat[col][row], sizeof(bMat[col][row]));
        tmp ^= 1;
        std::memcpy(&bMat[col][row], &tmp, sizeof(bMat[col][row]));

        //Check plankton::equal() on unequal matrices
        if (plankton::equal(aMat, bMat)) {
          tests::utils::error << "Unequal matrix comparison failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                               << std::endl;
          return false;
        }

        //Revert the change
        bMat[col][row] = aMat[col][row];
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testCopy() {
    plankton::Mat<T, cols, rows> aMat = {{0}};
    plankton::Mat<T, cols, rows> bMat = {{0}};
    randomFillMatrix(aMat);

    plankton::copy(aMat, bMat);
    if (!plankton::equal(aMat, bMat)) {
      tests::utils::error << "Matrix copy failed" << std::endl;
      tests::utils::normal << "  Result:\n" << plankton::formatMatrix(bMat) \
                           << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                           << std::endl;
      return false;
    }

    //Check matrices are fully preserved when copying to a max column count matrix
    plankton::Mat<T, 4, rows> cMat = {{0}};
    plankton::copy(aMat, bMat);
    plankton::copy(aMat, cMat);
    plankton::copy(cMat, aMat);
    if (!plankton::equal(aMat, bMat)) {
      tests::utils::error << "Matrix column count grow copy failed" << std::endl;
      tests::utils::normal << "  Result:\n" << plankton::formatMatrix(aMat) \
                           << "\n  Expected:\n" << plankton::formatMatrix(bMat) \
                           << std::endl;
      return false;
    }

    //Check matrices are fully preserved when copying to a min column count matrix
    plankton::Mat<T, 2, rows> dMat = {{0}};
    plankton::copy(aMat, dMat);
    for (unsigned int col = 0; col < 2; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if (aMat[col][row] != dMat[col][row]) {
          tests::utils::error << "Matrix column count shrink copy failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(dMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Check matrices are fully preserved when copying to a max row count matrix
    plankton::Mat<T, cols, 4> eMat = {{0}};
    plankton::copy(aMat, bMat);
    plankton::copy(aMat, eMat);
    plankton::copy(eMat, aMat);
    if (!plankton::equal(aMat, bMat)) {
      tests::utils::error << "Matrix row count grow copy failed" << std::endl;
      tests::utils::normal << "  Result:\n" << plankton::formatMatrix(aMat) \
                           << "\n  Expected:\n" << plankton::formatMatrix(bMat) \
                           << std::endl;
      return false;
    }

    //Check matrices are fully preserved when copying to a min row count matrix
    plankton::Mat<T, cols, 2> fMat = {{0}};
    plankton::copy(aMat, fMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < 2; row++) {
        if (aMat[col][row] != fMat[col][row]) {
          tests::utils::error << "Matrix row count shrink copy failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(fMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testCopyCast() {
    plankton::Mat<T, cols, rows> aMat = {{0}};
    plankton::Mat<double, cols, rows> bMat = {{0}};
    randomFillMatrix(aMat);

    plankton::copyCast(aMat, bMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((double)aMat[col][row] != bMat[col][row]) {
          tests::utils::error << "Matrix copy cast failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(bMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Check matrices are fully preserved when copying to a max column count matrix
    plankton::Mat<double, 4, rows> cMat = {{0}};
    plankton::copyCast(aMat, cMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((double)aMat[col][row] != cMat[col][row]) {
          tests::utils::error << "Matrix column count grow copy cast failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(cMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Check matrices are fully preserved when copying to a min column count matrix
    plankton::Mat<double, 2, rows> dMat = {{0}};
    plankton::copyCast(aMat, dMat);
    for (unsigned int col = 0; col < 2; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((double)aMat[col][row] != dMat[col][row]) {
          tests::utils::error << "Matrix column count shrink copy cast failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(dMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Check matrices are fully preserved when copying to a max row count matrix
    plankton::Mat<double, cols, 4> eMat = {{0}};
    plankton::copyCast(aMat, eMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((double)aMat[col][row] != eMat[col][row]) {
          tests::utils::error << "Matrix row count grow copy cast failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(eMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Check matrices are fully preserved when copying to a min row count matrix
    plankton::Mat<double, cols, 2> fMat = {{0}};
    plankton::copyCast(aMat, fMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < 2; row++) {
        if ((double)aMat[col][row] != fMat[col][row]) {
          tests::utils::error << "Matrix row count shrink copy cast failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(fMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(aMat) \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testSet() {
    plankton::Mat<T, cols, rows> aMat = {{0}};
    T a = randomScalar<T>();
    randomFillMatrix(aMat);

    //Test scalar set
    plankton::set(aMat, a);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if (aMat[col][row] != a) {
          tests::utils::error << "Matrix scalar set failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Expected: " << a \
                               << " at column " << col << ", row " << row << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testDiagonal() {
    constexpr unsigned int minSize = std::min(cols, rows);
    plankton::Mat<T, cols, rows> aMat = {{0}};
    plankton::Vec<T, minSize> minLengthVec = {0};
    randomFillVector(minLengthVec);

    //Test scalar diagonal
    plankton::diagonal(aMat, minLengthVec[0]);
    for (unsigned int i = 0; i < minSize; i++) {
      if (aMat[i][i] != minLengthVec[0]) {
        tests::utils::error << "Matrix scalar diagonal set failed" << std::endl;
        tests::utils::normal << "  Result:\n" << plankton::formatMatrix(aMat) \
                             << "\n  Expected: " << minLengthVec[0] \
                             << " at column " << i << ", row " << i << std::endl;
        return false;
      }
    }

    //Test vector diagonal
    plankton::diagonal(aMat, minLengthVec);
    for (unsigned int i = 0; i < minSize; i++) {
      if (aMat[i][i] != minLengthVec[i]) {
        tests::utils::error << "Matrix vector diagonal set failed" << std::endl;
        tests::utils::normal << "  Result:\n" << plankton::formatMatrix(aMat) \
                             << "\n  Expected: " << minLengthVec[i] \
                             << " at column " << i << ", row " << i << std::endl;
        return false;
      }
    }

    //Test matrix identity
    plankton::identity(aMat);
    for (unsigned int i = 0; i < minSize; i++) {
      if (aMat[i][i] != (T)1.0) {
        tests::utils::error << "Matrix identity set failed" << std::endl;
        tests::utils::normal << "  Result:\n" << plankton::formatMatrix(aMat) \
                             << "\n  Expected: " << (T)1.0 \
                             << " at column " << i << ", row " << i << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testAdd() {
    plankton::Mat<T, cols, rows> aMat = {{0}};
    plankton::Mat<T, cols, rows> bMat = {{0}};
    plankton::Mat<T, cols, rows> cMat = {{0}};
    randomFillMatrix(aMat);
    randomFillMatrix(bMat);

    //Test regular addition
    plankton::add(aMat, bMat, cMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] + bMat[col][row]) != cMat[col][row]) {
          tests::utils::error << "Matrix addition failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Test in-place addition
    plankton::copy(aMat, cMat);
    plankton::add(cMat, bMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] + bMat[col][row]) != cMat[col][row]) {
          tests::utils::error << "In-place matrix addition failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Test scalar addition
    plankton::add(aMat, bMat[0][0], cMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] + bMat[0][0]) != cMat[col][row]) {
          tests::utils::error << "Scalar matrix addition failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << bMat[0][0] \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Test in-place scalar addition
    plankton::copy(aMat, cMat);
    plankton::add(cMat, bMat[0][0]);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] + bMat[0][0]) != cMat[col][row]) {
          tests::utils::error << "In-place scalar matrix addition failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << bMat[0][0] \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testSub() {
    plankton::Mat<T, cols, rows> aMat = {{0}};
    plankton::Mat<T, cols, rows> bMat = {{0}};
    plankton::Mat<T, cols, rows> cMat = {{0}};
    randomFillMatrix(aMat);
    randomFillMatrix(bMat);

    //Test regular subtraction
    plankton::sub(aMat, bMat, cMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] - bMat[col][row]) != cMat[col][row]) {
          tests::utils::error << "Matrix subtraction failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Test in-place subtraction
    plankton::copy(aMat, cMat);
    plankton::sub(cMat, bMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] - bMat[col][row]) != cMat[col][row]) {
          tests::utils::error << "In-place matrix subtraction failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Test scalar subtraction
    plankton::sub(aMat, bMat[0][0], cMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] - bMat[0][0]) != cMat[col][row]) {
          tests::utils::error << "Scalar matrix subtraction failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << bMat[0][0] \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    //Test in-place scalar subtraction
    plankton::copy(aMat, cMat);
    plankton::sub(cMat, bMat[0][0]);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if ((T)(aMat[col][row] - bMat[0][0]) != cMat[col][row]) {
          tests::utils::error << "In-place scalar matrix subtraction failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << bMat[0][0] \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testTranspose() {
    plankton::Mat<T, cols, rows> aMat = {{0}};
    plankton::Mat<T, rows, cols> bMat = {{0}};
    randomFillMatrix(aMat);

    //Test transpose
    plankton::transpose(aMat, bMat);
    for (unsigned int col = 0; col < cols; col++) {
      for (unsigned int row = 0; row < rows; row++) {
        if (aMat[col][row] != bMat[row][col]) {
          tests::utils::error << "Matrix transpose failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Result:\n" << plankton::formatMatrix(bMat) \
                               << "\n  Expected: " << aMat[col][row] \
                               << " at output column " << row << ", row " << col \
                               << std::endl;
          return false;
        }
      }
    }

    //Test in-place square matrix transpose
    if constexpr (cols == rows) {
      plankton::copy(aMat, bMat);
      plankton::transpose(aMat, aMat);
      for (unsigned int col = 0; col < cols; col++) {
        for (unsigned int row = 0; row < rows; row++) {
          if (aMat[col][row] != bMat[row][col]) {
            tests::utils::error << "In-place matrix transpose failed" << std::endl;
            tests::utils::normal << "  Input:\n" << plankton::formatMatrix(bMat) \
                                 << "\n  Result:\n" << plankton::formatMatrix(aMat) \
                                 << "\n  Expected: " << bMat[col][row] \
                                 << " at output column " << row << ", row " << col \
                                 << std::endl;
            return false;
          }
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int colsA, unsigned int rowsA, unsigned int colsB>
            requires plankton::validMatrix<T, colsA, rowsA> &&
            plankton::validMatrix<T, colsB, colsA> && plankton::validVector<T, colsA> &&
            plankton::validVector<T, rowsA>
  bool testMultiply() {
    plankton::Mat<T, colsA, rowsA> aMat = {{0}};
    plankton::Mat<T, colsB, colsA> bMat = {{0}};
    plankton::Mat<T, colsB, rowsA> cMat = {{0}};
    plankton::Vec<T, colsA> aVec = {{0}};
    plankton::Vec<T, rowsA> bVec = {{0}};
    randomFillMatrix(aMat);
    randomFillMatrix(bMat);
    randomFillVector(aVec);

    //Test matrix-matrix multiplication
    plankton::multiply(aMat, bMat, cMat);
    for (unsigned int col = 0; col < colsB; col++) {
      for (unsigned int row = 0; row < rowsA; row++) {
        //Calculate expected value for the current index
        T sum = (T)0.0;
        for (unsigned int i = 0; i < colsA; i++) {
          sum += aMat[i][row] * bMat[col][i];
        }

        //Check returned value matches
        if (!roughly(sum, cMat[col][row])) {
          tests::utils::error << "Matrix-matrix multiplication failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                               << "\n  Result:\n" << plankton::formatMatrix(cMat) \
                               << "\n  Expected: " << sum \
                               << " at column " << col << ", row " << row \
                               << std::endl;
          return false;
        }
      }
    }

    //Test in-place matrix-matrix multiplication
    if constexpr ((colsA == rowsA) && (colsA == colsB)) {
      plankton::Mat<T, colsA, rowsA> dMat = {{0}};
      plankton::copy(aMat, dMat);
      plankton::multiply(aMat, bMat);
      for (unsigned int col = 0; col < colsA; col++) {
        for (unsigned int row = 0; row < rowsA; row++) {
          //Calculate expected value for the current index
          T sum = (T)0.0;
          for (unsigned int i = 0; i < colsA; i++) {
            sum += dMat[i][row] * bMat[col][i];
          }

          //Check returned value matches
          if (!roughly(sum, aMat[col][row])) {
            tests::utils::error << "In-place matrix-matrix multiplication failed" << std::endl;
            tests::utils::normal << "  Input:\n" << plankton::formatMatrix(dMat) \
                                 << "\n  Input:\n" << plankton::formatMatrix(bMat) \
                                 << "\n  Result:\n" << plankton::formatMatrix(aMat) \
                                 << "\n  Expected: " << sum \
                                 << " at column " << col << ", row " << row \
                                 << std::endl;
            return false;
          }
        }
      }
    }

    //Test matrix-vector multiplication
    plankton::multiply(aMat, aVec, bVec);
    for (unsigned int row = 0; row < rowsA; row++) {
      //Calculate expected value for the current index
      T sum = (T)0.0;
      for (unsigned int col = 0; col < colsA; col++) {
        sum += aMat[col][row] * aVec[col];
      }

      //Check returned value matches
      if (!roughly(sum, bVec[row])) {
        tests::utils::error << "Matrix-vector multiplication failed" << std::endl;
        tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                             << "\n  Input:\n" << plankton::formatVector(aVec) \
                             << "\n  Result:\n" << plankton::formatVector(bVec) \
                             << "\n  Expected: " << sum \
                             << " at index " << row << std::endl;
        return false;
      }
    }

    //Test in-place matrix-vector multiplication
    if constexpr ((colsA == rowsA) && (colsA == colsB)) {
      plankton::copy(aVec, bVec);
      plankton::multiply(aMat, aVec);
      for (unsigned int row = 0; row < rowsA; row++) {
        //Calculate expected value for the current index
        T sum = (T)0.0;
        for (unsigned int col = 0; col < colsA; col++) {
          sum += aMat[col][row] * bVec[col];
        }

        //Check returned value matches
        if (!roughly(sum, aVec[row])) {
          tests::utils::error << "In-place matrix-vector multiplication failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << plankton::formatVector(bVec) \
                               << "\n  Result:\n" << plankton::formatVector(aVec) \
                               << "\n  Expected: " << sum \
                               << " at index " << row << std::endl;
          return false;
        }
      }

      //Restore aVec
      plankton::copy(bVec, aVec);
    }

    //Test scalar multiplication
    plankton::Mat<T, colsA, rowsA> eMat = {{0}};
    plankton::multiply(aMat, aVec[0], eMat);
    for (unsigned int col = 0; col < colsA; col++) {
      for (unsigned int row = 0; row < rowsA; row++) {
        if ((T)(aMat[col][row] * aVec[0]) != eMat[col][row]) {
          tests::utils::error << "Matrix-scalar multiplication failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << aVec[0] \
                               << "\n  Result:\n" << plankton::formatMatrix(eMat) \
                               << "\n  Expected: " << (T)(aMat[col][row] * aVec[0]) \
                               << " at output column " << col << ", row " << row \
                               << std::endl;
          return false;
        }
      }
    }

    //Test in-place scalar multiplication
    plankton::copy(aMat, eMat);
    plankton::multiply(eMat, aVec[0]);
    for (unsigned int col = 0; col < colsA; col++) {
      for (unsigned int row = 0; row < rowsA; row++) {
        if ((T)(aMat[col][row] * aVec[0]) != eMat[col][row]) {
          tests::utils::error << "In-place matrix-scalar multiplication failed" << std::endl;
          tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                               << "\n  Input:\n" << aVec[0] \
                               << "\n  Result:\n" << plankton::formatMatrix(eMat) \
                               << "\n  Expected: " << (T)(aMat[col][row] * aVec[0]) \
                               << " at output column " << col << ", row " << row \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testDeterminant() {
    if constexpr (cols == rows) {
      plankton::Mat<T, cols, rows> aMat = {{0}};
      plankton::Vec<T, cols> aVec = {0};
      randomFillVector(aVec);

      T expected = (T)1.0;
      for (unsigned int i = 0; i < cols; i++) {
        expected *= aVec[i];
      }

      //Test determinant
      plankton::diagonal(aMat, aVec);
      T determinant = plankton::determinant(aMat);
      if (!roughly(determinant, expected)) {
        tests::utils::error << "Matrix determinant failed" << std::endl;
        tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                             << "\n  Result: " << determinant \
                             << "\n  Expected: " << expected \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testInverse() {
    //Only run tests for square matrices with enough precision for intermediates
    if constexpr ((cols == rows) && sizeof(T) >= 8) {
      plankton::Mat<T, cols, rows> aMat = {{0}};
      plankton::Mat<T, cols, rows> bMat = {{0}};
      plankton::Mat<T, cols, rows> cMat = {{0}};
      randomFillMatrix(aMat, (T)10);

      //Test matrix inverse if aMat is invertible
      if (plankton::determinant(aMat) != (T)0) {
        plankton::Mat<T, cols, rows> identityMat = {{0}};
        plankton::identity(identityMat);

        plankton::inverse(aMat, bMat);
        plankton::multiply(aMat, bMat, cMat);
        for (unsigned int col = 0; col < cols; col++) {
          for (unsigned int row = 0; row < rows; row++) {
            if (!roughly(std::round(cMat[col][row]), identityMat[col][row], (T)0.001)) {
              tests::utils::error << "Matrix inverse failed" << std::endl;
              tests::utils::normal << "  Input:\n" << plankton::formatMatrix(aMat) \
                                   << "\n  Result:\n" << plankton::formatMatrix(bMat) \
                                   << "\n  Product:\n" << plankton::formatMatrix(cMat) \
                                   << "\n  Expected: " << identityMat[col][row] \
                                   << " at product column " << col << ", row " << row \
                                   << std::endl;
              return false;
            }
          }
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testRotate(bool isDirection) {
    T wComponent = (T)0.0;
    if (!isDirection) {
      wComponent = (T)1.0;
    }

    //Test rotation matrix calculation
    if constexpr (cols == 4 && rows == 4) {
      const plankton::Vec<T, 3> baseX = {(T)1.0, (T)0.0, (T)0.0};
      const plankton::Vec<T, 3> baseY = {(T)0.0, (T)1.0, (T)0.0};
      const plankton::Vec<T, 3> baseZ = {(T)0.0, (T)0.0, (T)1.0};
      const plankton::Vec<T, 3> baseNegY = {(T)0.0, (T)-1.0, (T)0.0};

      //Calculate 3D normalised vector between x and z
      plankton::Vec<T, 3> baseXz = {0};
      plankton::normalise(plankton::add(baseX, baseZ, baseXz));

      //Calculate 3D normalised vector between x, y and z
      plankton::Vec<T, 3> baseXyz = {0};
      plankton::add(plankton::add(baseX, baseY, baseXyz), baseZ, baseXyz);
      plankton::normalise(baseXyz);

      /*
       - Apply the w component
       - This will be ignored if used as the axis
      */
      plankton::Vec<T, 4> x = {0};
      plankton::Vec<T, 4> y = {0};
      plankton::Vec<T, 4> z = {0};
      plankton::Vec<T, 4> negY = {0};
      plankton::Vec<T, 4> xz = {0};
      plankton::Vec<T, 4> xyz = {0};

      plankton::set(x, baseX, wComponent);
      plankton::set(y, baseY, wComponent);
      plankton::set(z, baseZ, wComponent);
      plankton::set(negY, baseNegY, wComponent);
      plankton::set(xz, baseXz, wComponent);
      plankton::set(xyz, baseXyz, wComponent);

      //NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members)
      struct TestData {
        const plankton::Vec<T, 4>& axis;
        const plankton::Vec<T, 4>& in;
        const plankton::Vec<T, 4>& out;
        T angle;
      };
      //NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)

      const TestData tests[11] = {
        //Convert between axes
        {y, x, z, -plankton::halfPi<T>},
        {z, y, x, -plankton::halfPi<T>},
        {x, z, y, -plankton::halfPi<T>},

        //Reflect axes
        {xz, x, z, plankton::pi<T>},
        {xz, z, x, plankton::pi<T>},
        {xz, y, negY, plankton::pi<T>},

        //Roll axes
        {xyz, y, z, plankton::twoPi<T> / (T)3.0},
        {xyz, z, x, plankton::twoPi<T> / (T)3.0},
        {xyz, x, y, plankton::twoPi<T> / (T)3.0},

        //Recover x and z from xz
        {y, xz, x, plankton::pi<T> / (T)4.0},
        {y, xz, z, -plankton::pi<T> / (T)4.0}
      };

      const int totalTests = sizeof(tests) / sizeof(TestData);
      for (int testIndex = 0; testIndex < totalTests; testIndex++) {
        //Prepare matrix storage
        plankton::Mat<T, 4> identityMat = {{0}};
        plankton::Mat<T, 4> rotMat = {{0}};
        plankton::identity(identityMat);

        //Correct the axis vector size
        plankton::Vec<T, 3> axis = {0};
        plankton::copy(tests[testIndex].axis, axis);

        //Calculate the matrix and rotate the point
        plankton::Vec<T, 4> result = {0};
        plankton::rotate(identityMat, tests[testIndex].angle, axis, rotMat);
        plankton::multiply(rotMat, tests[testIndex].in, result);

        //Check calculated point matches expected
        for (unsigned int i = 0; i < 4; i++) {
          if (!roughly(result[i], tests[testIndex].out[i])) {
            tests::utils::error << "Matrix rotate failed" << std::endl;
            tests::utils::normal << "  Input axis:\n" << plankton::formatVector(axis) \
                                 << "\n  Input vector:\n" << plankton::formatVector(tests[testIndex].in) \
                                 << "\n  Rotation matrix:\n" << plankton::formatMatrix(rotMat) \
                                 << "\n  Output vector:\n" << plankton::formatVector(result) \
                                 << "\n  Expected output vector:\n" << plankton::formatVector(tests[testIndex].out) \
                                 << std::endl;
            return false;
          }
        }

        //Create the rotation matrix in-place, then verify it
        plankton::Mat<T, 4> newRotMat = {{0}};
        plankton::rotate(plankton::identity(newRotMat), tests[testIndex].angle, axis);
        if (!plankton::equal(newRotMat, rotMat)) {
          tests::utils::error << "In-place matrix rotate failed" << std::endl;
          tests::utils::normal << "  Result:\n" << plankton::formatMatrix(newRotMat) \
                               << "\n  Expected:\n" << plankton::formatMatrix(rotMat) \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testScale(bool isDirection) {
    T wComponent = (T)0.0;
    if (!isDirection) {
      wComponent = (T)1.0;
    }

    //Test scale matrix calculation
    if constexpr (cols == 4 && rows == 4) {
      //Prepare input and ratios
      plankton::Vec<T, 4> inVec = {0};
      plankton::Vec<T, 4> outVec = {0};
      plankton::Vec<T, 3> scaleVec = {0};
      randomFillVector(inVec);
      randomFillVector(scaleVec);
      inVec[3] = wComponent;

      //Create the scale matrix
      plankton::Mat<T, 4> identityMat = {{0}};
      plankton::Mat<T, 4> scaleMat = {{0}};
      plankton::scale(plankton::identity(identityMat), scaleVec, scaleMat);

      //Scale the point and verify it
      plankton::multiply(scaleMat, inVec, outVec);
      plankton::Vec<T, 4> wideScaleVec = {0};
      plankton::set(wideScaleVec, scaleVec, (T)1.0);
      for (unsigned int i = 0; i < 4; i++) {
        if (!roughly(inVec[i] * wideScaleVec[i], outVec[i])) {
          tests::utils::error << "Matrix scale failed" << std::endl;
          tests::utils::normal << "  Input scale:\n" << plankton::formatVector(scaleVec) \
                               << "\n  Input vector:\n" << plankton::formatVector(inVec) \
                               << "\n  Scale matrix:\n" << plankton::formatMatrix(scaleMat) \
                               << "\n  Output vector:\n" << plankton::formatVector(outVec) \
                               << "\n  Expected: " << inVec[i] * wideScaleVec[i] \
                               << " at index " << i << std::endl;
          return false;
        }
      }

      //Create the scale matrix in-place, then verify it
      plankton::Mat<T, 4> newScaleMat = {{0}};
      plankton::scale(plankton::identity(newScaleMat), scaleVec);
      if (!plankton::equal(newScaleMat, scaleMat)) {
        tests::utils::error << "In-place matrix scale failed" << std::endl;
        tests::utils::normal << "  Result:\n" << plankton::formatMatrix(newScaleMat) \
                             << "\n  Expected:\n" << plankton::formatMatrix(scaleMat) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testTranslate(bool isDirection) {
    T wComponent = (T)0.0;
    if (!isDirection) {
      wComponent = (T)1.0;
    }

    //Test translation matrix calculation
    if constexpr (cols == 4 && rows == 4) {
      //Prepare input and translation
      plankton::Vec<T, 4> inVec = {0};
      plankton::Vec<T, 4> outVec = {0};
      plankton::Vec<T, 3> translationVec = {0};
      randomFillVector(inVec);
      randomFillVector(translationVec);
      inVec[3] = wComponent;

      //Create the translation matrix
      plankton::Mat<T, 4> identityMat = {{0}};
      plankton::Mat<T, 4> translationMat = {{0}};
      plankton::translate(plankton::identity(identityMat), translationVec, translationMat);

      //Translate the point and verify it
      plankton::multiply(translationMat, inVec, outVec);
      plankton::Vec<T, 4> wideTranslationVec = {0};
      plankton::copy(translationVec, wideTranslationVec);
      for (unsigned int i = 0; i < 4; i++) {
        if (!isDirection) {
          /*
           - Check that the point was translated by the vector
           - The w component should remain unchanged
          */
          if (!roughly(inVec[i] + wideTranslationVec[i], outVec[i])) {
            tests::utils::error << "Matrix translation failed" << std::endl;
            tests::utils::normal << "  Input translation:\n" << plankton::formatVector(translationVec) \
                                 << "\n  Input point:\n" << plankton::formatVector(inVec) \
                                 << "\n  Translation matrix:\n" << plankton::formatMatrix(translationMat) \
                                 << "\n  Output point:\n" << plankton::formatVector(outVec) \
                                 << "\n  Expected: " << inVec[i] + wideTranslationVec[i] \
                                 << " at index " << i << std::endl;
            return false;
          }
        } else {
          /*
           - Check that the direction was unchanged
          */
          if (!roughly(inVec[i], outVec[i])) {
            tests::utils::error << "Matrix translation failed" << std::endl;
            tests::utils::normal << "  Input translation:\n" << plankton::formatVector(translationVec) \
                                 << "\n  Input vector:\n" << plankton::formatVector(inVec) \
                                 << "\n  Translation matrix:\n" << plankton::formatMatrix(translationMat) \
                                 << "\n  Output vector:\n" << plankton::formatVector(outVec) \
                                 << "\n  Expected output vector: " << plankton::formatVector(inVec) \
                                 << std::endl;
            return false;
          }
        }
      }

      //Create the translation matrix in-place, then verify it
      plankton::Mat<T, 4> newTranslationMat = {{0}};
      plankton::translate(plankton::identity(newTranslationMat), translationVec);
      if (!plankton::equal(newTranslationMat, translationMat)) {
        tests::utils::error << "In-place matrix translation failed" << std::endl;
        tests::utils::normal << "  Result:\n" << plankton::formatMatrix(newTranslationMat) \
                             << "\n  Expected:\n" << plankton::formatMatrix(translationMat) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testLookAt() {
    //Test view matrix calculation
    if constexpr ((cols == 4 && rows == 4) && sizeof(T) >= 8) {
      //Prepare view matrix parameters
      plankton::Vec<T, 3> cameraVec = {0};
      plankton::Vec<T, 3> targetVec = {0};
      plankton::Vec<T, 3> upVec = {0};
      randomFillVector(cameraVec, (T)10.0);
      randomFillVector(targetVec, (T)10.0);
      plankton::normalise(randomFillVector(upVec, (T)10.0));

      //Filter out scenarios where the camera is exactly up or down
      plankton::Vec<T, 3> cameraDirectionVec = {0};
      plankton::normalise(plankton::sub(targetVec, cameraVec, cameraDirectionVec));
      for (unsigned int i = 0; i < 3; i++) {
        if (roughly(cameraDirectionVec[i], upVec[i])) {
          return true;
        }
      }

      //Create the view matrix
      plankton::Mat<T, 4> viewMat = {{0}};
      plankton::lookAt(cameraVec, targetVec, upVec, viewMat);

      //Vectors for tests
      plankton::Vec<T, 4> originWideVec = {0};
      plankton::Vec<T, 4> cameraWideVec = {0};
      plankton::Vec<T, 4> targetWideVec = {0};
      plankton::Vec<T, 4> negZVec = {(T)0.0, (T)0.0, (T)-1.0, (T)0.0};
      plankton::copy(cameraVec, cameraWideVec);
      plankton::copy(targetVec, targetWideVec);

      //Coordinate 1 unit away from the camera, towards the target
      plankton::Vec<T, 4> cameraTargetPosWideVec = {0};
      plankton::sub(targetWideVec, cameraWideVec, cameraTargetPosWideVec);
      plankton::normalise(cameraTargetPosWideVec);
      plankton::add(cameraTargetPosWideVec, cameraWideVec, cameraTargetPosWideVec);

      //Set 4th components
      cameraWideVec[3] = (T)1.0;
      originWideVec[3] = (T)1.0;
      cameraTargetPosWideVec[3] = (T)1.0;
      negZVec[3] = (T)1.0;

      //NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members)
      struct TestData {
        const plankton::Vec<T, 4>& in;
        const plankton::Vec<T, 4>& out;
      };
      //NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)

      const TestData tests[2] = {
        {cameraWideVec, originWideVec},
        {cameraTargetPosWideVec, negZVec}
      };

      const int totalTests = sizeof(tests) / sizeof(TestData);
      for (int testIndex = 0; testIndex < totalTests; testIndex++) {
        //Apply the view matrix and verify it
        plankton::Vec<T, 4> outVec = {0};
        plankton::multiply(viewMat, tests[testIndex].in, outVec);

        for (unsigned int i = 0; i < 4; i++) {
          if (!roughly(tests[testIndex].out[i], outVec[i])) {
            tests::utils::error << "View matrix calculation failed" << std::endl;
            tests::utils::normal << "  Input camera position:\n" << plankton::formatVector(cameraVec) \
                                 << "\n  Input target position:\n" << plankton::formatVector(targetVec) \
                                 << "\n  Input up vector:\n" << plankton::formatVector(upVec) \
                                 << "\n  Input point:\n" << plankton::formatVector(tests[testIndex].in) \
                                 << "\n  View matrix:\n" << plankton::formatMatrix(viewMat) \
                                 << "\n  Output point:\n" << plankton::formatVector(outVec) \
                                 << "\n  Expected:\n" << plankton::formatVector(tests[testIndex].out) \
                                 << std::endl;
            return false;
          }
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testPerspective() {
    //Test perspective projection matrix calculation
    if constexpr ((cols == 4 && rows == 4)) {
      plankton::Vec<T, 4> inVec = {(T)0.0, (T)0.0, (T)0.0, (T)1.0};
      plankton::Vec<T, 4> outVec = {0};

      //Pick random matrix parameters and calculate the matrix
      T fov = randomScalar<T>();
      T aspectRatio = randomScalar<T>();
      T nearPlane = (T)0.1;
      T farPlane = (T)100.0;
      plankton::Mat<T, 4> perspectiveMat = {{0}};
      plankton::perspective(fov, aspectRatio, nearPlane, farPlane, perspectiveMat);

      //Test near plane perspective divide
      inVec[2] = -nearPlane;
      plankton::multiply(perspectiveMat, inVec, outVec);
      plankton::divide(outVec, outVec[3]);
      if (!roughly(outVec[2], -(T)1.0)) {
        tests::utils::error << "Perspective projection matrix calculation failed" << std::endl;
        tests::utils::normal << "  Input field of view: " << fov \
                             << "\n  Input aspect ratio: " << aspectRatio \
                             << "\n  Input near plane: " << nearPlane \
                             << "\n  Input far plane: " << farPlane \
                             << "\n  Perspective projection matrix:\n" << plankton::formatMatrix(perspectiveMat) \
                             << "\n  Output vector:\n" << plankton::formatVector(outVec) \
                             << "\n  Expected: " << -(T)1.0 << " at index 2 " \
                             << std::endl;
        return false;
      }

      //Test far plane perspective divide
      inVec[2] = -farPlane;
      plankton::multiply(perspectiveMat, inVec, outVec);
      plankton::divide(outVec, outVec[3]);
      if (!roughly(outVec[2], (T)1.0)) {
        tests::utils::error << "Perspective projection matrix calculation failed" << std::endl;
        tests::utils::normal << "  Input field of view: " << fov \
                             << "\n  Input aspect ratio: " << aspectRatio \
                             << "\n  Input near plane: " << nearPlane \
                             << "\n  Input far plane: " << farPlane \
                             << "\n  Perspective projection matrix:\n" << plankton::formatMatrix(perspectiveMat) \
                             << "\n  Output vector:\n" << plankton::formatVector(outVec) \
                             << "\n  Expected: " << (T)1.0 << " at index 2 " \
                             << std::endl;
        return false;
      }
    }

    return true;
  }
}

namespace tests {
  template <typename T, unsigned int cols, unsigned int rows>
            requires plankton::validMatrix<T, cols, rows>
  bool testMatrix(std::string_view typeName) {
    tests::utils::normal << "Testing " << cols << "x" << rows << " " \
                         << typeName << " matrices" << std::endl;

    //Test plankton::data()
    if (!templates::testData<T, cols, rows>()) {
      return false;
    }

    for (int i = 0; i < 10000; i++) {
      //Test plankton::equal()
      if (!templates::testEqual<T, cols, rows>()) {
        return false;
      }

      //Test plankton::copy()
      if (!templates::testCopy<T, cols, rows>()) {
        return false;
      }

      //Test plankton::copyCast()
      if (!templates::testCopyCast<T, cols, rows>()) {
        return false;
      }

      //Test plankton::set()
      if (!templates::testSet<T, cols, rows>()) {
        return false;
      }

      //Test plankton::diagonal() and plankton::identity()
      if (!templates::testDiagonal<T, cols, rows>()) {
        return false;
      }

      //Test plankton::add()
      if (!templates::testAdd<T, cols, rows>()) {
        return false;
      }

      //Test plankton::sub()
      if (!templates::testSub<T, cols, rows>()) {
        return false;
      }

      //Test plankton::transpose()
      if (!templates::testTranspose<T, cols, rows>()) {
        return false;
      }

      //Test plankton::multiply()
      if (!templates::testMultiply<T, cols, rows, 2>()) {
        return false;
      }
      if (!templates::testMultiply<T, cols, rows, 3>()) {
        return false;
      }
      if (!templates::testMultiply<T, cols, rows, 4>()) {
        return false;
      }

      //Test plankton::determinant()
      if (!templates::testDeterminant<T, cols, rows>()) {
        return false;
      }

      //Test plankton::inverse()
      if (!templates::testInverse<T, cols, rows>()) {
        return false;
      }

      //Test plankton::scale() with directions
      if (!templates::testScale<T, cols, rows>(true)) {
        return false;
      }

      //Test plankton::scale() with positions
      if (!templates::testScale<T, cols, rows>(false)) {
        return false;
      }

      //Test plankton::translate() with directions
      if (!templates::testTranslate<T, cols, rows>(true)) {
        return false;
      }

      //Test plankton::translate() with positions
      if (!templates::testTranslate<T, cols, rows>(false)) {
        return false;
      }

      //Test plankton::lookAt()
      if (!templates::testLookAt<T, cols, rows>()) {
        return false;
      }

      //Test plankton::perspective()
      if (!templates::testPerspective<T, cols, rows>()) {
        return false;
      }
    }

    //Test plankton::rotate() with directions
    if (!templates::testRotate<T, cols, rows>(true)) {
      return false;
    }

    //Test plankton::rotate() with positions
    return templates::testRotate<T, cols, rows>(false);
  }
}

namespace tests {
  bool testFloatx2x2();
  bool testFloatx2x3();
  bool testFloatx2x4();
  bool testDoublex2x2();
  bool testDoublex2x3();
  bool testDoublex2x4();

  bool testFloatx3x2();
  bool testFloatx3x3();
  bool testFloatx3x4();
  bool testDoublex3x2();
  bool testDoublex3x3();
  bool testDoublex3x4();

  bool testFloatx4x2();
  bool testFloatx4x3();
  bool testFloatx4x4();
  bool testDoublex4x2();
  bool testDoublex4x3();
  bool testDoublex4x4();
}

#endif
