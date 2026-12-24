#ifndef PLANKTONFORMAT
#define PLANKTONFORMAT

#include <string>

#include "../maths/matrixTypes.hpp"
#include "../maths/quaternionTypes.hpp"
#include "../maths/vectorTypes.hpp"
#include "../visibility.hpp"

namespace PLANKTON_EXPOSED plankton {
  inline namespace utils {
    template<typename T, unsigned int cols, unsigned int rows>
             requires validMatrix<T, cols, rows>
    inline std::string formatMatrix(const Mat<T, cols, rows>& matrix) {
      std::string result;
      for (unsigned int row = 0; row < rows; row++) {
        if (row != 0) {
          result += '\n';
        }

        for (unsigned int col = 0; col < cols; col++) {
          if (col != 0) {
            result += ", ";
          }

          result += std::to_string(matrix[col][row]);
        }
      }

      return result;
    }

    template<typename T> requires validQuaternion<T>
    inline std::string formatQuaternion(const Quat<T>& quaternion) {
      std::string result;
      for (unsigned int i = 0; i < 4; i++) {
        if (i != 0) {
          result += ", ";
        }

        result += std::to_string(quaternion[0][i]);
      }

      return result;
    }

    template<typename T, unsigned int size> requires validVector<T, size>
    inline std::string formatVector(const Vec<T, size>& vector) {
      std::string result;
      for (unsigned int i = 0; i < size; i++) {
        if (i != 0) {
          result += ", ";
        }

        result += std::to_string(vector[i]);
      }

      return result;
    }
  }
}

#endif
