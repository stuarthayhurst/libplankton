#ifndef QUATERNIONTESTTEMPLATES
#define QUATERNIONTESTTEMPLATES

#include <cmath>
#include <iostream>
#include <string_view>

#include <plankton/plankton.hpp>

#include "../support.hpp"
#include "../utils/utils.hpp"

namespace templates {
  template <typename T> requires plankton::validQuaternion<T>
  bool testData() {
    plankton::Quat<T> aQuat = {{0}};

    if ((void*)plankton::data(aQuat) != (void*)&aQuat) {
      tests::utils::error << "Data pointer has a different address to the quaternion" << std::endl;
      tests::utils::normal << "  Result:   " << (void*)plankton::data(aQuat) \
                           << "\n  Expected: " << (void*)&aQuat << std::endl;
      return false;
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testCopy() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Quat<T> bQuat = {{0}};
    randomFillQuaternion(aQuat);

    plankton::copy(aQuat, bQuat);
    for (unsigned int i = 0; i < 4; i++) {
      if (aQuat[0][i] != bQuat[0][i]) {
        tests::utils::error << "Quaternion copy failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatQuaternion(bQuat) \
                             << "\n  Expected: " << plankton::formatQuaternion(aQuat) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testCopyCast() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Quat<float> bQuat = {{0}};
    plankton::Quat<double> cQuat = {{0}};
    randomFillQuaternion(aQuat);

    plankton::copyCast(aQuat, bQuat);
    for (unsigned int i = 0; i < 4; i++) {
      if ((float)aQuat[0][i] != bQuat[0][i]) {
        tests::utils::error << "Quaternion copy cast failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatQuaternion(bQuat) \
                             << "\n  Expected: " << plankton::formatQuaternion(aQuat) \
                             << std::endl;
        return false;
      }
    }

    plankton::copyCast(aQuat, cQuat);
    for (unsigned int i = 0; i < 4; i++) {
      if ((double)aQuat[0][i] != cQuat[0][i]) {
        tests::utils::error << "Quaternion copy cast failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatQuaternion(cQuat) \
                             << "\n  Expected: " << plankton::formatQuaternion(aQuat) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testInit() {
    //NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members)
    struct TestData {
      T xAngle;
      T yAngle;
      T zAngle;
      plankton::Quat<T> out;
    };
    //NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)

    const TestData tests[9] = {
      //No rotation
      {(T)0.0, (T)0.0, (T)0.0, {{(T)0.0, (T)0.0, (T)0.0, (T)1.0}}},

      //Complete rotation in each axis
      {plankton::twoPi<T>, (T)0.0, (T)0.0, {{(T)0.0, (T)0.0, (T)0.0, (T)-1.0}}},
      {(T)0.0, plankton::twoPi<T>, (T)0.0, {{(T)0.0, (T)0.0, (T)0.0, (T)-1.0}}},
      {(T)0.0, (T)0.0, plankton::twoPi<T>, {{(T)0.0, (T)0.0, (T)0.0, (T)-1.0}}},
      {plankton::twoPi<T>, plankton::twoPi<T>, plankton::twoPi<T>, {{(T)0.0, (T)0.0, (T)0.0, (T)-1.0}}},

      //Half rotation in each axis
      {plankton::pi<T>, (T)0.0, (T)0.0, {{(T)1.0, (T)0.0, (T)0.0, (T)0.0}}},
      {(T)0.0, plankton::pi<T>, (T)0.0, {{(T)0.0, (T)1.0, (T)0.0, (T)0.0}}},
      {(T)0.0, (T)0.0, plankton::pi<T>, {{(T)0.0, (T)0.0, (T)1.0, (T)0.0}}},
      {plankton::pi<T>, plankton::pi<T>, plankton::pi<T>, {{(T)0.0, (T)0.0, (T)0.0, (T)1.0}}}
    };

    const int totalTests = sizeof(tests) / sizeof(TestData);
    for (int testIndex = 0; testIndex < totalTests; testIndex++) {
      //Prepare quaternion storage
      plankton::Quat<T> outQuat = {{0}};

      //Initialise the quaternion
      plankton::fromEuler(outQuat, tests[testIndex].xAngle,
                          tests[testIndex].yAngle, tests[testIndex].zAngle);

      //Compare the result to the expected
      for (int i = 0; i < 4; i++) {
        if (!roughly(outQuat[0][i], tests[testIndex].out[0][i])) {
          tests::utils::error << "Quaternion Euler angle initialisation failed" << std::endl;
          tests::utils::normal << "  Result:   " << plankton::formatQuaternion(outQuat) \
                               << "\n  Expected: " << plankton::formatQuaternion(tests[testIndex].out) \
                               << std::endl;
          return false;
        }
      }

      //Check the same results are given from a vector of angles
      plankton::Quat<T> outQuatAlt = {{0}};
      const plankton::Vec<T, 3> angleVec = {
        tests[testIndex].xAngle, tests[testIndex].yAngle, tests[testIndex].zAngle
      };
      plankton::fromEuler(outQuatAlt, angleVec);
      for (int i = 0; i < 3; i++) {
        if (outQuatAlt[0][i] != outQuat[0][i]) {
          tests::utils::error << "Quaternion Euler angle vector initialisation failed" << std::endl;
          tests::utils::normal << "  Result:   " << plankton::formatQuaternion(outQuatAlt) \
                               << "\n  Expected: " << plankton::formatQuaternion(outQuat) \
                               << std::endl;
          return false;
        }
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testToEuler() {
    if constexpr (sizeof(T) >= 8) {
      plankton::Quat<T> aQuat = {{0}};
      plankton::Vec<T, 3> aVec = {0};
      plankton::Vec<T, 3> angleVec = {0};

      //Initialise a random angle vector and corresponding quaternion
      plankton::fromEuler(aQuat, randomFillVector(angleVec, plankton::twoPi<T>));

      //Get angles out of the quaternion
      plankton::toEuler(aQuat, aVec);

      //Check the angles match
      T sumA = (T)1.0;
      T sumB = (T)1.0;
      for (int i = 0; i < 3; i++) {
        sumA *= std::sin(aVec[i]);
        sumB *= std::sin(angleVec[i]);
      }

      if (!roughly(sumA, sumB)) {
        tests::utils::error << "Quaternion Euler angle recovery failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatVector(aVec) \
                             << "\n  Expected: " << plankton::formatVector(angleVec) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testDot() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Quat<T> bQuat = {{0}};
    plankton::Vec<T, 3> angleVecA = {0};
    plankton::Vec<T, 3> angleVecB = {0};

    //Initialise two pairs of random angle vectors and corresponding quaternions
    plankton::fromEuler(aQuat, randomFillVector(angleVecA, plankton::twoPi<T>));
    plankton::fromEuler(bQuat, randomFillVector(angleVecB, plankton::twoPi<T>));

    T sum = (T)0;
    for (int i = 0; i < 4; i++) {
      sum += aQuat[0][i] * bQuat[0][i];
    }

    //Test dot product
    if (!roughly(plankton::dot(aQuat, bQuat), sum)) {
      tests::utils::error << "Quaternion dot product failed" << std::endl;
      tests::utils::normal << "  Input:    " << plankton::formatQuaternion(aQuat) \
                           << "\n  Input:    " << plankton::formatQuaternion(bQuat) \
                           << "\n  Result:   " << plankton::dot(aQuat, bQuat) \
                           << "\n  Expected: " << sum << std::endl;
      return false;
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testConjugate() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Quat<T> bQuat = {{0}};
    plankton::Quat<T> cQuat = {{0}};
    plankton::Vec<T, 3> angleVec = {0};
    plankton::fromEuler(aQuat, randomFillVector(angleVec, plankton::twoPi<T>));

    //Test conjugate calculation
    plankton::conjugate(aQuat, bQuat);
    bool valid = true;
    for (int i = 0; i < 3; i++) {
      if (-aQuat[0][i] != bQuat[0][i]) {
        valid = false;
        break;
      }
    }

    if (!valid || aQuat[0][3] != bQuat[0][3]) {
      tests::utils::error << "Quaternion conjugate calculation failed" << std::endl;
      tests::utils::normal << "  Input:  " << plankton::formatQuaternion(aQuat) \
                           << "\n  Result: " << plankton::formatQuaternion(bQuat) \
                           << std::endl;
      return false;
    }

    //Test in-place conjugate calculation
    plankton::copy(aQuat, cQuat);
    plankton::conjugate(aQuat);
    for (int i = 0; i < 4; i++) {
      if (aQuat[0][i] != bQuat[0][i]) {
        tests::utils::error << "In-place quaternion conjugate calculation failed" << std::endl;
        tests::utils::normal << "  Input:    " << plankton::formatQuaternion(cQuat) \
                             << "\n  Result:   " << plankton::formatQuaternion(aQuat) \
                             << "\n  Expected: " << plankton::formatQuaternion(bQuat) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testLength() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Vec<T, 3> angleVec = {0};
    plankton::fromEuler(aQuat, randomFillVector(angleVec, plankton::twoPi<T>));

    T sum = (T)0;
    for (int i = 0; i < 4; i++) {
      sum += aQuat[0][i] * aQuat[0][i];
    }
    T length = (T)std::sqrt(sum);

    //Test vector length
    if (!roughly(plankton::length(aQuat), length)) {
      tests::utils::error << "Quaternion length calculation failed" << std::endl;
      tests::utils::normal << "  Input:    " << plankton::formatQuaternion(aQuat) \
                           << "\n  Result:   " << plankton::length(aQuat) \
                           << "\n  Expected: " << length << std::endl;

      return false;
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testNormalise() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Quat<T> bQuat = {{0}};
    plankton::Vec<T, 3> angleVec = {0};
    plankton::fromEuler(aQuat, randomFillVector(angleVec, plankton::twoPi<T>));

    //Skip (effectively) zero length quaternions
    T length = plankton::length(aQuat);
    if (length == 0) {
      return true;
    }

    //Test regular normalisation
    plankton::normalise(aQuat, bQuat);
    for (int i = 0; i < 4; i++) {
      if (!roughly((T)(aQuat[0][i] / length), bQuat[0][i])) {
        tests::utils::error << "Quaternion normalisation failed" << std::endl;
        tests::utils::normal << "  Input:    " << plankton::formatQuaternion(aQuat) \
                             << "\n  Result:   " << plankton::formatQuaternion(bQuat) \
                             << "\n  Expected: " << (T)(aQuat[0][i] / length) \
                             << " at index " << i << std::endl;
        return false;
      }
    }

    //Test in-place normalisation
    plankton::copy(aQuat, bQuat);
    plankton::normalise(bQuat);
    for (int i = 0; i < 4; i++) {
      if (!roughly((T)(aQuat[0][i] / length), bQuat[0][i])) {
        tests::utils::error << "In-place quaternion normalisation failed" << std::endl;
        tests::utils::normal << "  Input:    " << plankton::formatQuaternion(aQuat) \
                             << "\n  Result:   " << plankton::formatQuaternion(bQuat) \
                             << "\n  Expected: " << (T)(aQuat[0][i] / length) \
                             << " at index " << i << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testInverse() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Quat<T> bQuat = {{0}};
    plankton::Quat<T> cQuat = {{0}};
    plankton::Quat<T> dQuat = {{0}};
    plankton::Vec<T, 3> angleVecA = {0};
    plankton::Vec<T, 3> angleVecB = {0};

    plankton::fromEuler(aQuat, randomFillVector(angleVecA, plankton::twoPi<T>));
    plankton::fromEuler(bQuat, randomFillVector(angleVecB, plankton::twoPi<T>));

    plankton::inverse(aQuat, cQuat);

    //Check that multiplying aQuat by its inverse gives no rotation
    plankton::multiply(aQuat, cQuat, dQuat);
    const plankton::Quat<T> expectedQuat = {{(T)0.0, (T)0.0, (T)0.0, (T)1.0}};
    for (int i = 0; i < 4; i++) {
      if (!roughly(dQuat[0][i], expectedQuat[0][i])) {
        tests::utils::error << "Quaternion inverse failed" << std::endl;
        tests::utils::normal << "  Input:  " << plankton::formatQuaternion(aQuat) \
                             << "\n  Result: " << plankton::formatQuaternion(cQuat) \
                             << std::endl;
        return false;
      }
    }

    //Test in-place quaternion inverse
    plankton::copy(aQuat, bQuat);
    plankton::inverse(aQuat);
    for (int i = 0; i < 4; i++) {
      if (!roughly(aQuat[0][i], cQuat[0][i])) {
        tests::utils::error << "In-place quaternion inverse failed" << std::endl;
        tests::utils::normal << "  Input:    " << plankton::formatQuaternion(bQuat) \
                             << "\n  Result:   " << plankton::formatQuaternion(aQuat) \
                             << "\n  Expected: " << plankton::formatQuaternion(cQuat) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testMultiplyQuat() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Quat<T> bQuat = {{0}};
    plankton::Quat<T> cQuat = {{0}};
    plankton::Quat<T> dQuat = {{0}};
    plankton::Quat<T> eQuat = {{0}};
    plankton::Quat<T> fQuat = {{0}};
    plankton::Vec<T, 3> angleVec = {0};
    randomFillVector(angleVec, plankton::twoPi<T>);

    //Initialise quaternions using the angles
    plankton::fromEuler(aQuat, angleVec[0], (T)0.0, (T)0.0);
    plankton::fromEuler(bQuat, (T)0.0, angleVec[1], (T)0.0);
    plankton::fromEuler(cQuat, (T)0.0, (T)0.0, angleVec[2]);

    //Multiply each axis quaternion together
    plankton::multiply(cQuat, plankton::multiply(bQuat, aQuat, dQuat), eQuat);

    //Test multiplied quaternion matches initialised quaternion
    plankton::fromEuler(fQuat, angleVec);
    if (!roughly(std::abs(plankton::dot(fQuat, eQuat)), (T)1.0)) {
      tests::utils::error << "Quaternion-quaternion multiplication failed" << std::endl;
      tests::utils::normal << "  Result:   " << plankton::formatQuaternion(eQuat) \
                           << "\n  Expected: " << plankton::formatQuaternion(fQuat) \
                           << std::endl;
      return false;
    }

    //Test the in-place variant matches the regular variant
    plankton::multiply(cQuat, plankton::multiply(bQuat, aQuat));
    for (int i = 0; i < 4; i++) {
      if (cQuat[0][i] != eQuat[0][i]) {
        tests::utils::error << "In-place quaternion-quaternion multiplication failed" << std::endl;
        tests::utils::normal << "  Result:   " << plankton::formatQuaternion(cQuat) \
                             << "\n  Expected: " << plankton::formatQuaternion(eQuat) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testMultiplyVec() {
    //NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members)
    struct TestData {
      const plankton::Vec<T, 3> angleVec;
      plankton::Vec<T, 3> in;
      plankton::Vec<T, 3> out;
    };
    //NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)

    TestData tests[8] = {
      { //Convert between axes
        {-plankton::halfPi<T>, (T)0.0, (T)0.0},
        {(T)0.0, (T)0.0, (T)1.0},
        {(T)0.0, (T)1.0, (T)0.0}
      }, {
        {(T)0.0, -plankton::halfPi<T>, (T)0.0},
        {(T)1.0, (T)0.0, (T)0.0},
        {(T)0.0, (T)0.0, (T)1.0}
      }, {
        {(T)0.0, (T)0.0, -plankton::halfPi<T>},
        {(T)0.0, (T)1.0, (T)0.0},
        {(T)1.0, (T)0.0, (T)0.0}
      },

      { //Complete turns
        {plankton::twoPi<T>, plankton::twoPi<T>, plankton::twoPi<T>},
        {(T)1.0, (T)0.0, (T)0.0},
        {(T)1.0, (T)0.0, (T)0.0}
      }, {
        {plankton::twoPi<T>, plankton::twoPi<T>, plankton::twoPi<T>},
        {(T)0.0, (T)1.0, (T)0.0},
        {(T)0.0, (T)1.0, (T)0.0}
      }, {
        {plankton::twoPi<T>, plankton::twoPi<T>, plankton::twoPi<T>},
        {(T)0.0, (T)0.0, (T)1.0},
        {(T)0.0, (T)0.0, (T)1.0}
      },

      { //Recover x and z from xz
        {(T)0.0, plankton::pi<T> / (T)4.0, (T)0.0},
        {(T)1.0, (T)0.0, (T)1.0},
        {(T)1.0, (T)0.0, (T)0.0}
      }, {
        {(T)0.0, -plankton::pi<T> / (T)4.0, (T)0.0},
        {(T)1.0, (T)0.0, (T)1.0},
        {(T)0.0, (T)0.0, (T)1.0}
      }
    };

    const int totalTests = sizeof(tests) / sizeof(TestData);
    for (int testIndex = 0; testIndex < totalTests; testIndex++) {
      //Prepare the quaternion
      plankton::Quat<T> aQuat = {{0}};
      plankton::fromEuler(aQuat, tests[testIndex].angleVec);

      //Normalise test data
      plankton::normalise(tests[testIndex].in);
      plankton::normalise(tests[testIndex].out);

      //Rotate the point
      plankton::Vec<T, 3> outVec = {0};
      plankton::multiply(aQuat, tests[testIndex].in, outVec);

      //Check the rotated point matches the expected
      for (int i = 0; i < 3; i++) {
        if (!roughly(outVec[i], tests[testIndex].out[i])) {
          tests::utils::error << "Quaternion-vector multiplication failed" << std::endl;
          tests::utils::normal << "  Quaternion: " << plankton::formatQuaternion(aQuat) \
                               << "\n  Result:     " << plankton::formatVector(outVec) \
                               << "\n  Expected:   " << plankton::formatVector(tests[testIndex].out) \
                               << std::endl;
          return false;
        }
      }

      //Repeat with a widened vector
      plankton::Vec<T, 4> outVecWide = {0};
      plankton::Vec<T, 4> inVecWide = {0};
      plankton::set(inVecWide, tests[testIndex].in, (T)1.0);
      plankton::multiply(aQuat, inVecWide, outVecWide);

      //Check the wider rotated point matches the expected
      plankton::Vec<T, 4> expectedOutVecWide = {0};
      plankton::set(expectedOutVecWide, tests[testIndex].out, (T)1.0);
      for (int i = 0; i < 4; i++) {
        if (!roughly(outVecWide[i], expectedOutVecWide[i])) {
          tests::utils::error << "Quaternion-vector multiplication failed" << std::endl;
          tests::utils::normal << "  Quaternion: " << plankton::formatQuaternion(aQuat) \
                               << "\n  Result:     " << plankton::formatVector(outVecWide) \
                               << "\n  Expected:   " << plankton::formatVector(expectedOutVecWide) \
                               << std::endl;
          return false;
        }
      }

      //Repeat regular length test in-place
      plankton::Vec<T, 3> inVec = {0};
      plankton::copy(tests[testIndex].in, inVec);
      plankton::multiply(aQuat, inVec);
      if (!plankton::equal(inVec, outVec)) {
        tests::utils::error << "Quaternion-vector multiplication failed" << std::endl;
        tests::utils::normal << "  Quaternion: " << plankton::formatQuaternion(aQuat) \
                             << "\n  Result:     " << plankton::formatVector(inVec) \
                             << "\n  Expected:   " << plankton::formatVector(outVec) \
                             << std::endl;
        return false;
      }

      //Repeat wide length test in-place
      plankton::Vec<T, 4> inVecWideInplace = {0};
      plankton::copy(inVecWide, inVecWideInplace);
      plankton::multiply(aQuat, inVecWideInplace);
      if (!plankton::equal(inVecWideInplace, outVecWide)) {
        tests::utils::error << "Quaternion-vector multiplication failed" << std::endl;
        tests::utils::normal << "  Quaternion: " << plankton::formatQuaternion(aQuat) \
                             << "\n  Result:     " << plankton::formatVector(inVecWideInplace) \
                             << "\n  Expected:   " << plankton::formatVector(outVecWide) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }

  template <typename T> requires plankton::validQuaternion<T>
  bool testToMatrix() {
    plankton::Quat<T> aQuat = {{0}};
    plankton::Vec<T, 4> aVec = {0};
    plankton::Vec<T, 4> bVec = {0};
    plankton::Vec<T, 4> cVec = {0};
    plankton::Vec<T, 3> angleVec = {0};
    randomFillVector(aVec);
    plankton::fromEuler(aQuat, randomFillVector(angleVec, plankton::twoPi<T>));

    //Apply the quaternion to a point
    plankton::multiply(aQuat, aVec, bVec);

    //Calculate rotation matrix equivalent, apply to another point
    plankton::Mat<T, 4> aMat = {{0}};
    plankton::multiply(plankton::toMatrix(aQuat, aMat), aVec, cVec);

    //Check 4x4 matrix conversion results
    for (int i = 0; i < 4; i++) {
      if (!roughly(bVec[i], cVec[i], (T)0.01)) {
        tests::utils::error << "Quaternion to 4x4 matrix conversion failed" << std::endl;
        tests::utils::normal << "  Quaternion: " << plankton::formatQuaternion(aQuat) \
                             << "\n  Matrix result:\n" << plankton::formatMatrix(aMat) \
                             << "\n  Input vector:\n" << plankton::formatVector(aVec) \
                             << "\n  Quaternion output vector:\n" << plankton::formatVector(bVec) \
                             << "\n  Matrix output vector:\n" << plankton::formatVector(cVec) \
                             << std::endl;
        return false;
      }
    }

    //Repeat with a 3x3 matrix
    plankton::Vec<T, 3> aVecShort = {0};
    plankton::Vec<T, 3> bVecShort = {0};
    plankton::Vec<T, 3> cVecShort = {0};
    randomFillVector(aVecShort);

    //Apply the quaternion to a point
    plankton::multiply(aQuat, aVecShort, bVecShort);

    //Calculate rotation matrix equivalent, apply to another point
    plankton::Mat<T, 3> bMat = {{0}};
    plankton::toMatrix(aQuat, bMat);
    plankton::multiply(bMat, aVecShort, cVecShort);

    //Check 3x3 matrix conversion results
    for (int i = 0; i < 3; i++) {
      if (!roughly(bVecShort[i], cVecShort[i], (T)0.01)) {
        tests::utils::error << "Quaternion to 3x3 matrix conversion failed" << std::endl;
        tests::utils::normal << "  Quaternion: " << plankton::formatQuaternion(aQuat) \
                             << "\n  Matrix result:\n" << plankton::formatMatrix(bMat) \
                             << "\n  Input vector:\n" << plankton::formatVector(aVecShort) \
                             << "\n  Quaternion output vector:\n" << plankton::formatVector(bVecShort) \
                             << "\n  Matrix output vector:\n" << plankton::formatVector(cVecShort) \
                             << std::endl;
        return false;
      }
    }

    return true;
  }
}

namespace tests {
  template <typename T> requires plankton::validQuaternion<T>
  bool testQuaternion(std::string_view typeName) {
    tests::utils::normal << "Testing " << typeName << " quaternions" << std::endl;

    //Test plankton::data()
    if (!templates::testData<T>()) {
      return false;
    }

    for (int i = 0; i < 10000; i++) {
      //Test plankton::copy()
      if (!templates::testCopy<T>()) {
        return false;
      }

      //Test plankton::copyCast()
      if (!templates::testCopyCast<T>()) {
        return false;
      }

      //Test plankton::toEuler()
      if (!templates::testToEuler<T>()) {
        return false;
      }

      //Test plankton::dot()
      if (!templates::testDot<T>()) {
        return false;
      }

      //Test plankton::conjugate()
      if (!templates::testConjugate<T>()) {
        return false;
      }

      //Test plankton::length()
      if (!templates::testLength<T>()) {
        return false;
      }

      //Test plankton::normalise()
      if (!templates::testNormalise<T>()) {
        return false;
      }

      //Test plankton::inverse()
      if (!templates::testInverse<T>()) {
        return false;
      }

      //Test plankton::multiply() for quaternion-quaternion
      if (!templates::testMultiplyQuat<T>()) {
        return false;
      }

      //Test plankton::toMatrix()
      if (!templates::testToMatrix<T>()) {
        return false;
      }
    }

    //Test plankton::multiply() for quaternion-vector
    if (!templates::testMultiplyVec<T>()) {
      return false;
    }

    //Test plankton::fromEuler()
    return templates::testInit<T>();
  }
}

namespace tests {
  bool testFloatQuat();
  bool testDoubleQuat();
}

#endif
