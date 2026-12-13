#ifndef PLANKTONANGLE
#define PLANKTONANGLE

#include <numbers>
#include <type_traits>

#include "../visibility.hpp"

namespace PLANKTON_INTERNAL plankton {
  inline namespace maths {
    template <typename T> requires std::is_floating_point_v<T>
    constexpr T pi = std::numbers::pi_v<T>;

    template <typename T> requires std::is_floating_point_v<T>
    constexpr T twoPi = (std::numbers::pi_v<T> * (T)2.0);

    template <typename T> requires std::is_floating_point_v<T>
    constexpr T halfPi = (std::numbers::pi_v<T> / (T)2.0);

    template <typename T> requires std::is_floating_point_v<T>
    constexpr T radians(T angle) {
      return (angle / (T)180.0) * plankton::pi<T>;
    }

    template <typename T> requires std::is_floating_point_v<T>
    constexpr T degrees(T angle) {
      return (angle / plankton::pi<T>) * (T)180.0;
    }

    template <typename T> requires std::is_floating_point_v<T>
    constexpr T smallestAngleDelta(T angleA, T angleB) {
      T angleDelta = angleA - angleB;
      if (angleDelta < -plankton::pi<T>) {
        angleDelta += plankton::twoPi<T>;
      } else if (angleDelta > plankton::pi<T>) {
        angleDelta -= plankton::twoPi<T>;
      }

      return angleDelta;
    }
  }
}

#endif
