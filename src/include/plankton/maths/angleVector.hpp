#ifndef PLANKTONANGLEVECTOR
#define PLANKTONANGLEVECTOR

#include <cmath>
#include <type_traits>

#include "vector.hpp"
#include "vectorTypes.hpp"

#include "../visibility.hpp"

namespace PLANKTON_INTERNAL plankton {
  inline namespace maths {
    template <typename T> requires std::is_floating_point_v<T> && validVector<T, 3>
    constexpr plankton::Vec<T, 3>& calculateDirection(T horizontal, T vertical,
                                                      plankton::Vec<T, 3>& dest) {
      const plankton::Vec<T, 3> direction = {
        std::cos(vertical) * std::sin(horizontal),
        std::sin(vertical),
        std::cos(vertical) * std::cos(horizontal)
      };

      return plankton::copy(direction, dest);
    }

    template <typename T> requires std::is_floating_point_v<T> && validVector<T, 3>
    constexpr plankton::Vec<T, 3>& calculateDirection(T horizontalAngle,
                                                      plankton::Vec<T, 3>& dest) {
      const plankton::Vec<T, 3> direction = {
        std::sin(horizontalAngle), 0.0f, std::cos(horizontalAngle)
      };

      return plankton::copy(direction, dest);
    }

    template <typename T> requires std::is_floating_point_v<T> && validVector<T, 3>
    inline T calculateVerticalAngle(const plankton::Vec<T, 3>& direction) {
      plankton::Vec<T, 3> normalisedDirection = {0};
      plankton::normalise(direction, normalisedDirection);
      return std::asin(normalisedDirection[1]);
    }

    template <typename T> requires std::is_floating_point_v<T> && validVector<T, 3>
    inline T calculateHorizontalAngle(const plankton::Vec<T, 3>& direction) {
      plankton::Vec<T, 3> normalisedDirection = {0};
      plankton::copy(direction, normalisedDirection);
      normalisedDirection[1] = (T)0.0;

      plankton::normalise(normalisedDirection);
      return std::atan2(normalisedDirection[0], normalisedDirection[2]);
    }
  }
}

#endif
