#ifndef VECTORTESTTEMPLATES
#define VECTORTESTTEMPLATES

#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string_view>
#include <type_traits>

#include <plankton/plankton.hpp>

#include "../support.hpp"
#include "../utils/utils.hpp"

namespace templates {
  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testNamedVec() {
    plankton::Vec<T, size> aVec = {0};
    plankton::NamedVec<T, size> namedAVec(aVec);

    if (&namedAVec.x != &aVec[0]) {
      tests::utils::error << "Named vector has a different address to its underlying vector" << std::endl;
      tests::utils::normal << "  Result:   " << (void*)&namedAVec.x \
                           << "\n  Expected: " << (void*)&aVec[0] << std::endl;
      return false;
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testData() {
    plankton::Vec<T, size> aVec = {0};

    if ((void*)plankton::data(aVec) != (void*)&aVec) {
      tests::utils::error << "Data pointer has a different address to the vector" << std::endl;
      tests::utils::normal << "  Result:   " << (void*)plankton::data(aVec) \
                           << "\n  Expected: " << (void*)&aVec << std::endl;
      return false;
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testEqual() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    randomFillVector(aVec);

    //Set bVec to aVec
    for (unsigned int i = 0; i < size; i++) {
      bVec[i] = aVec[i];
    }

    //Check plankton::equal() on equal vectors
    if (!plankton::equal(aVec, bVec)) {
      tests::utils::error << "Equal vector comparison failed" << std::endl;
      tests::utils::normal << "  Input: " << plankton::formatVector(aVec) \
                           << "\n  Input: " << plankton::formatVector(bVec) \
                           << std::endl;
      return false;
    }

    for (unsigned int i = 0; i < size; i++) {
      //Safely guarantee a modification to bVec
      uintmax_t tmp = 0;
      std::memcpy(&tmp, &bVec[i], sizeof(bVec[i]));
      tmp ^= 1;
      std::memcpy(&bVec[i], &tmp, sizeof(bVec[i]));

      //Check plankton::equal() on unequal vectors
      if (plankton::equal(aVec, bVec)) {
        tests::utils::error << "Unequal vector comparison failed" << std::endl;
        tests::utils::normal << "  Input: " << plankton::formatVector(aVec) \
                             << "\n  Input: " << plankton::formatVector(bVec) \
                             << std::endl;
        return false;
      }

      //Revert the change
      bVec[i] = aVec[i];
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testCopy() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    randomFillVector(aVec);

    plankton::copy(aVec, bVec);
    if (!plankton::equal(aVec, bVec)) {
      tests::utils::error << "Vector copy failed" << std::endl;
      tests::utils::normal << "  Result:   " << plankton::formatVector(bVec) \
                           << "\n  Expected: " << plankton::formatVector(aVec) \
                           << std::endl;
      return false;
    }

    //Check vectors are fully preserved when copying to a max size vector
    plankton::Vec<T, 4> cVec = {0};
    plankton::copy(aVec, bVec);
    plankton::copy(aVec, cVec);
    plankton::copy(cVec, aVec);
    if (!plankton::equal(aVec, bVec)) {
      tests::utils::error << "Vector grow copy failed" << std::endl;
      tests::utils::normal << "  Result:   " << plankton::formatVector(aVec) \
                           << "\n  Expected: " << plankton::formatVector(bVec) \
                           << std::endl;
      return false;
    }

    //Check relevant parts are preserved when copying to a min size vector
    plankton::Vec<T, 2> dVec = {0};
    plankton::copy(aVec, dVec);
    if (aVec[0] != dVec[0] || aVec[1] != dVec[1]) {
      tests::utils::error << "Vector shrink copy failed" << std::endl;
      tests::utils::normal << "  Result:   " << plankton::formatVector(dVec) \
                           << "\n  Expected: " << plankton::formatVector(aVec)
                           << std::endl;
      return false;
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testCopyCast() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<double, size> bVec = {0};
    randomFillVector(aVec);

    plankton::copyCast(aVec, bVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((double)aVec[i] != bVec[i]) {
        tests::utils::error << "Vector copy cast failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatVector(bVec) \
                             << "\n  Expected: " << plankton::formatVector(aVec)
                             << std::endl;
        return false;
      }
    }

    //Check vectors are fully preserved when copying to a max size vector
    plankton::Vec<double, 4> cVec = {0};
    plankton::copyCast(aVec, cVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((double)aVec[i] != cVec[i]) {
        tests::utils::error << "Vector grow copy cast failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatVector(cVec) \
                             << "\n  Expected: " << plankton::formatVector(aVec)
                             << std::endl;
        return false;
      }
    }

    //Check relevant parts are preserved when copying to a min size vector
    plankton::Vec<double, 2> dVec = {0};
    plankton::copyCast(aVec, dVec);
    if ((double)aVec[0] != dVec[0] || (double)aVec[1] != dVec[1]) {
      tests::utils::error << "Vector shrink copy cast failed" << std::endl;
      tests::utils::normal << "  Result:   " << plankton::formatVector(dVec) \
                           << "\n  Expected: " << plankton::formatVector(aVec)
                           << std::endl;
      return false;
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testSet() {
    plankton::Vec<T, size> aVec = {0};
    randomFillVector(aVec);
    T b = randomScalar<T>();

    //Test vector scalar initialisation
    plankton::set(aVec, b);
    for (unsigned int i = 0; i < size; i++) {
      if (aVec[i] != b) {
        tests::utils::error << "Vector set failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatVector(aVec) \
                             << "\n  Expected: " << b \
                             << " at index " << i << std::endl;
        return false;
      }
    }

    //Test vector vector-scalar initialisation
    if constexpr (size >= 3) {
      plankton::Vec<T, size - 1> bVec = {0};
      randomFillVector(bVec);

      plankton::set(aVec, bVec, b);
      for (unsigned int i = 0; i < size - 1; i++) {
        if (aVec[i] != bVec[i]) {
          tests::utils::error << "Vector-scalar set failed" << std::endl;
          tests::utils::normal << "  Result:   " << plankton::formatVector(aVec) \
                               << "\n  Expected: " << bVec[i] \
                               << " at index " << i << std::endl;
          return false;
        }
      }

      if (aVec[size - 1] != b) {
        tests::utils::error << "Individual scalar set failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatVector(aVec) \
                             << "\n  Expected: " << b \
                             << " at index " << size - 1 << std::endl;
        return false;
      }
    }

    //Test full, individual vector initialisation
    plankton::Vec<T, size> cVec = {0};
    randomFillVector(cVec);
    if constexpr (size == 2) {
      plankton::set(aVec, cVec[0], cVec[1]);
    } else if constexpr (size == 3) {
      plankton::set(aVec, cVec[0], cVec[1], cVec[2]);
    } else if constexpr (size == 4) {
      plankton::set(aVec, cVec[0], cVec[1], cVec[2], cVec[3]);
    }

    for (unsigned int i = 0; i < size - 1; i++) {
      if (aVec[i] != cVec[i]) {
        tests::utils::error << "Vector set failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatVector(aVec) \
                             << "\n  Expected: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testAdd() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    plankton::Vec<T, size> cVec = {0};
    T d = randomScalar<T>();
    randomFillVector(aVec);
    randomFillVector(bVec);

    //Test regular addition
    plankton::add(aVec, bVec, cVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] + bVec[i]) != cVec[i]) {
        tests::utils::error << "Vector addition failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << plankton::formatVector(bVec) \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Test in-place addition
    plankton::copy(aVec, cVec);
    plankton::add(cVec, bVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] + bVec[i]) != cVec[i]) {
        tests::utils::error << "In-place vector addition failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << plankton::formatVector(bVec) \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Test scalar addition
    plankton::add(aVec, d, cVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] + d) != cVec[i]) {
        tests::utils::error << "Scalar vector addition failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << d \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Test in-place scalar addition
    plankton::copy(aVec, cVec);
    plankton::add(cVec, d);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] + d) != cVec[i]) {
        tests::utils::error << "In-place scalar vector addition failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << d \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testSub() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    plankton::Vec<T, size> cVec = {0};
    T d = randomScalar<T>();
    randomFillVector(aVec);
    randomFillVector(bVec);

    //Test regular subtraction
    plankton::sub(aVec, bVec, cVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] - bVec[i]) != cVec[i]) {
        tests::utils::error << "Vector subtraction failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << plankton::formatVector(bVec) \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Test in-place subtraction
    plankton::copy(aVec, cVec);
    plankton::sub(cVec, bVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] - bVec[i]) != cVec[i]) {
        tests::utils::error << "In-place vector subtraction failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << plankton::formatVector(bVec) \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Test scalar subtraction
    plankton::sub(aVec, d, cVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] - d) != cVec[i]) {
        tests::utils::error << "Scalar vector subtraction failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << d \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Test in-place scalar subtraction
    plankton::copy(aVec, cVec);
    plankton::sub(cVec, d);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] - d) != cVec[i]) {
        tests::utils::error << "In-place scalar vector subtraction failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << d \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testScale() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    plankton::Vec<T, size> cVec = {0};
    T d = randomScalar<T>();
    randomFillVector(aVec);
    randomFillVector(bVec);

    //Test regular scaling
    plankton::scale(aVec, d, cVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] * d) != cVec[i]) {
        tests::utils::error << "Vector scaling failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << d \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Test in-place scaling
    plankton::copy(aVec, cVec);
    plankton::scale(cVec, d);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] * d) != cVec[i]) {
        tests::utils::error << "In-place vector scaling failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << d \
                             << "\n  Result: " << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testDivide() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    T c = randomScalar<T>();
    randomFillVector(aVec);

    //Avoid division by zero
    if (c == (T)0) {
      c++;
    }

    //Test regular division
    plankton::divide(aVec, c, bVec);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] / c) != bVec[i]) {
        tests::utils::error << "Vector division failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << c \
                             << "\n  Result: " << plankton::formatVector(bVec) \
                             << std::endl;
        return false;
      }
    }

    //Test in-place division
    plankton::copy(aVec, bVec);
    plankton::divide(bVec, c);
    for (unsigned int i = 0; i < size; i++) {
      if ((T)(aVec[i] / c) != bVec[i]) {
        tests::utils::error << "In-place vector division failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                             << "\n  Input:  " << c \
                             << "\n  Result: " << plankton::formatVector(bVec) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testNegate() {
    if constexpr (std::is_signed_v<T>) {
      plankton::Vec<T, size> aVec = {0};
      plankton::Vec<T, size> bVec = {0};
      randomFillVector(aVec);

      //Test regular negation
      plankton::negate(aVec, bVec);
      for (unsigned int i = 0; i < size; i++) {
        if (aVec[i] != -bVec[i]) {
          tests::utils::error << "Vector negation failed" << std::endl;
          tests::utils::normal << "  Input:  " << plankton::formatVector(aVec) \
                               << "\n  Result: " << plankton::formatVector(bVec) \
                               << std::endl;
          return false;
        }
      }

      //Test in-place negtation
      plankton::copy(aVec, bVec);
      plankton::negate(aVec);
      for (unsigned int i = 0; i < size; i++) {
        if (aVec[i] != -bVec[i]) {
          tests::utils::error << "In-place vector negation failed" << std::endl;
          tests::utils::normal << "  Input:  " << plankton::formatVector(bVec) \
                               << "\n  Result: " << plankton::formatVector(aVec) \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testLength() {
    plankton::Vec<T, size> aVec = {0};
    randomFillVector(aVec);

    T sum = (T)0;
    for (unsigned int i = 0; i < size; i++) {
      sum += aVec[i] * aVec[i];
    }
    T length = (T)std::sqrt(sum);

    //Test vector length
    if (!roughly(plankton::length(aVec), length)) {
      tests::utils::error << "Vector length calculation failed" << std::endl;
      tests::utils::normal << "  Input:    " << plankton::formatVector(aVec) \
                           << "\n  Result:   " << plankton::length(aVec) \
                           << "\n  Expected: " << length << std::endl;

      return false;
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testNormalise() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    randomFillVector(aVec);

    //Skip (effectively) zero length vectors
    T length = plankton::length(aVec);
    if (length == 0) {
      return true;
    }

    //Test regular normalisation
    plankton::normalise(aVec, bVec);
    for (unsigned int i = 0; i < size; i++) {
      if (!roughly((T)(aVec[i] / length), bVec[i])) {
        tests::utils::error << "Vector normalisation failed" << std::endl;
        tests::utils::normal << "  Input:    " << plankton::formatVector(aVec) \
                             << "\n  Result:   " << plankton::formatVector(bVec) \
                             << "\n  Expected: " << (T)(aVec[i] / length) \
                             << " at index " << i << std::endl;
        return false;
      }
    }

    //Test in-place normalisation
    plankton::copy(aVec, bVec);
    plankton::normalise(bVec);
    for (unsigned int i = 0; i < size; i++) {
      if (!roughly((T)(aVec[i] / length), bVec[i])) {
        tests::utils::error << "In-place vector normalisation failed" << std::endl;
        tests::utils::normal << "  Input:    " << plankton::formatVector(aVec) \
                             << "\n  Result:   " << plankton::formatVector(bVec) \
                             << "\n  Expected: " << (T)(aVec[i] / length) \
                             << " at index " << i << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testDot() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    randomFillVector(aVec);
    randomFillVector(bVec);

    T sum = (T)0;
    for (unsigned int i = 0; i < size; i++) {
      sum += aVec[i] * bVec[i];
    }

    //Test dot product
    if (!roughly(plankton::dot(aVec, bVec), sum)) {
      tests::utils::error << "Vector dot product failed" << std::endl;
      tests::utils::normal << "  Input:    " << plankton::formatVector(aVec) \
                           << "\n  Input:    " << plankton::formatVector(bVec) \
                           << "\n  Result:   " << plankton::dot(aVec, bVec) \
                           << "\n  Expected: " << sum << std::endl;
      return false;
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testCross() {
    if constexpr (size == 3) {
      plankton::Vec<T, 3> aVec = {0};
      plankton::Vec<T, 3> bVec = {0};
      plankton::Vec<T, 3> cVec = {0};
      randomFillVector(aVec);
      randomFillVector(bVec);

      //Test cross product
      plankton::cross(aVec, bVec, cVec);
      for (unsigned int i = 0; i < 3; i++) {
        const unsigned int oneOffset = (i + 1) % 3;
        const unsigned int twoOffset = (i + 2) % 3;
        T component = (aVec[oneOffset] * bVec[twoOffset]) - (aVec[twoOffset] * bVec[oneOffset]);
        if (cVec[i] != component) {
          tests::utils::error << "Vector cross product failed" << std::endl;
          tests::utils::normal << "  Input:    " << plankton::formatVector(aVec) \
                               << "\n  Input:    " << plankton::formatVector(bVec) \
                               << "\n  Result:   " << plankton::formatVector(cVec) \
                               << "\n  Expected: " << component \
                               << " at index " << i << std::endl;

          return false;
        }
      }
    }

    return true;
  }

  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testDistance() {
    plankton::Vec<T, size> aVec = {0};
    plankton::Vec<T, size> bVec = {0};
    randomFillVector(aVec);
    randomFillVector(bVec);

    //Swap elements that would cause a negative for promoted types
    if constexpr (std::is_same_v<T, unsigned char> || std::is_same_v<T, unsigned short>) {
      for (unsigned int i = 0; i < size; i++) {
        if (aVec[i] > bVec[i]) {
          T temp = aVec[i];
          aVec[i] = bVec[i];
          bVec[i] = temp;
        }
      }
    }

    T sum = (T)0;
    for (unsigned int i = 0; i < size; i++) {
      T diff = bVec[i] - aVec[i];
      sum += (T)(diff * diff);
    }
    T distance = (T)std::sqrt(sum);

    //Test vector distance
    if (!roughly(plankton::distance(aVec, bVec), distance)) {
      tests::utils::error << "Vector distance failed" << std::endl;
      tests::utils::normal << "  Input:    " << plankton::formatVector(aVec) \
                           << "\n  Input:    " << plankton::formatVector(bVec) \
                           << "\n  Result:   " << plankton::distance(aVec, bVec) \
                           << "\n  Expected: " << distance << std::endl;
      return false;
    }

    return true;
  }
}

namespace tests {
  template <typename T, unsigned int size> requires plankton::validVector<T, size>
  bool testVector(std::string_view typeName) {
    tests::utils::normal << "Testing " << size << "x " << typeName << " vectors" << std::endl;

    //Test NamedVec
    if (!templates::testNamedVec<T, size>()) {
      return false;
    }

    //Test plankton::data()
    if (!templates::testData<T, size>()) {
      return false;
    }

    for (int i = 0; i < 10000; i++) {
      //Test plankton::equal()
      if (!templates::testEqual<T, size>()) {
        return false;
      }

      //Test plankton::copy()
      if (!templates::testCopy<T, size>()) {
        return false;
      }

      //Test plankton::copyCast()
      if (!templates::testCopyCast<T, size>()) {
        return false;
      }

      //Test plankton::set()
      if (!templates::testSet<T, size>()) {
        return false;
      }

      //Test plankton::add()
      if (!templates::testAdd<T, size>()) {
        return false;
      }

      //Test plankton::sub()
      if (!templates::testSub<T, size>()) {
        return false;
      }

      //Test plankton::scale()
      if (!templates::testScale<T, size>()) {
        return false;
      }

      //Test plankton::divide()
      if (!templates::testDivide<T, size>()) {
        return false;
      }

      //Test plankton::negate()
      if (!templates::testNegate<T, size>()) {
        return false;
      }

      //Test plankton::length()
      if (!templates::testLength<T, size>()) {
        return false;
      }

      //Test plankton::normalise()
      if (!templates::testNormalise<T, size>()) {
        return false;
      }

      //Test plankton::dot()
      if (!templates::testDot<T, size>()) {
        return false;
      }

      //Test plankton::cross()
      if (!templates::testCross<T, size>()) {
        return false;
      }

      //Test plankton::distance()
      if (!templates::testDistance<T, size>()) {
        return false;
      }
    }

    return true;
  }
}

namespace tests {
  bool testInt32x2();
  bool testInt64x2();
  bool testUInt32x2();
  bool testUInt64x2();
  bool testFloatx2();
  bool testDoublex2();

  bool testInt32x3();
  bool testInt64x3();
  bool testUInt32x3();
  bool testUInt64x3();
  bool testFloatx3();
  bool testDoublex3();

  bool testInt32x4();
  bool testInt64x4();
  bool testUInt32x4();
  bool testUInt64x4();
  bool testFloatx4();
  bool testDoublex4();
}

#endif
