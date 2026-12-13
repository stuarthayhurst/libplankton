#ifndef TESTTEMPLATESUPPORT
#define TESTTEMPLATESUPPORT

#include <cmath>
#include <limits>
#include <type_traits>

#include <plankton/plankton.hpp>

template <typename T>
T randomScalar(double limit = 10000.0) {
  if constexpr (std::is_unsigned_v<T>) {
    return plankton::utils::random<T>();
  } else if constexpr (std::is_integral_v<T>) {
    return plankton::utils::random<T>((T)std::sqrt(std::numeric_limits<T>::max()));
  } else {
    return plankton::utils::random<T>((T)limit);
  }
}

template <typename T, unsigned int size>
         requires plankton::validVector<T, size>
plankton::Vec<T, size>& randomFillVector(plankton::Vec<T, size>& vec,
                                         double limit = 10000.0) {
  if constexpr (std::is_unsigned_v<T>) {
    plankton::utils::random<T>(vec);
  } else if constexpr (std::is_integral_v<T>) {
    plankton::utils::random<T>(vec, (T)std::sqrt(std::numeric_limits<T>::max() / size));
  } else {
    plankton::utils::random<T>(vec, (T)limit);
  }

  return vec;
}

template <typename T, unsigned int cols, unsigned int rows>
          requires plankton::validMatrix<T, cols, rows>
plankton::Mat<T, cols, rows>& randomFillMatrix(plankton::Mat<T, cols, rows>& mat,
                                               double limit = 10000.0) {
  for (unsigned int col = 0; col < cols; col++) {
    for (unsigned int row = 0; row < rows; row++) {
      mat[col][row] = plankton::utils::random<T>((T)limit);
    }
  }

  return mat;
}

template <typename T> requires plankton::validQuaternion<T>
plankton::Quat<T>& randomFillQuaternion(plankton::Quat<T>& quat,
                                        double limit = 10000.0) {
  for (unsigned int i = 0; i < 4; i++) {
    quat[0][i] = plankton::utils::random<T>((T)limit);
  }

  return quat;
}

template <typename T>
          requires plankton::vectorType<T> || plankton::matrixType<T> ||
          plankton::validQuaternion<T>
bool roughly(T a, T b, double epsilon = 1e-5) {
  if constexpr (std::is_integral_v<T>) {
    return (a == b);
  } else {
    return std::abs(a - b) <= std::max((T)epsilon, std::max(std::abs(a), std::abs(b)) * (T)0.001);
  }
}

#endif
