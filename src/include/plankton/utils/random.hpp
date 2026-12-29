//Changes must be copied to libtangle (https://github.com/stuarthayhurst/libtangle)

#ifndef PLANKTONRANDOM
#define PLANKTONRANDOM

#include <limits>
#include <random>

#include "../maths/vectorTypes.hpp"
#include "../visibility.hpp"

namespace PLANKTON_EXPOSED plankton {
  inline namespace utils {
    namespace internal {
      //Don't use these directly, use the helpers instead
      //NOLINTBEGIN(cppcoreguidelines-avoid-non-const-global-variables)
      inline thread_local std::random_device r;
      inline thread_local std::default_random_engine engine(r());
      //NOLINTEND(cppcoreguidelines-avoid-non-const-global-variables)
    }

    /*
     - Return a random value of a given type from the closed interval [lower, upper]
       - Negative numbers are supported
    */
    template <typename T> requires std::is_integral_v<T> || std::is_floating_point_v<T>
    inline T random(T lower, T upper) {
      if constexpr (std::is_integral_v<T>) {
        return std::uniform_int_distribution<T>{lower, upper}(internal::engine);
      } else {
        const T upperBoundClosed = std::nextafter(upper, std::numeric_limits<T>::max());
        return std::uniform_real_distribution<T>{lower, upperBoundClosed}(internal::engine);
      }
    }

    //Return a random value of a given type from the closed interval [0, upper]
    template <typename T> requires std::is_integral_v<T> || std::is_floating_point_v<T>
    inline T random(T upper) {
      return random(T(0.0), upper);
    }

    //Return a random value of a given type from the closed interval [0, max]
    template <typename T> requires std::is_integral_v<T> || std::is_floating_point_v<T>
    inline T random() {
      return random(std::numeric_limits<T>::max());
    }

    /*
     - Return a random value of a given type from the open interval [lower, upper)
       - Negative numbers are supported
    */
    template <typename T> requires std::is_integral_v<T> || std::is_floating_point_v<T>
    inline T randomOpen(T lower, T upper) {
      if constexpr (std::is_integral_v<T>) {
        return std::uniform_int_distribution<T>{lower, upper - (T)1}(internal::engine);
      } else {
        return std::uniform_real_distribution<T>{lower, upper}(internal::engine);
      }
    }

    //Return a random value of a given type from the open interval [0, upper)
    template <typename T> requires std::is_integral_v<T> || std::is_floating_point_v<T>
    inline T randomOpen(T upper) {
      return randomOpen(T(0.0), upper);
    }

    //Return a random value of a given type from the open interval [0, max)
    template <typename T> requires std::is_integral_v<T> || std::is_floating_point_v<T>
    inline T randomOpen() {
      return randomOpen(std::numeric_limits<T>::max());
    }

    /*
     - Return true according to the probability passed
       - The probability is the chance of returning true
    */
    inline bool randomBool(double probability) {
      const double result = std::uniform_real_distribution<double>{0, 1.0}(internal::engine);
      return result < probability;
    }

    //Return true 50% of the time
    inline bool randomBool() {
      return randomBool(0.5);
    }

    /*
     - Fill a vector with random values of a given type from the closed interval [lower, upper]
       - Negative numbers are supported
    */
    template <typename T, unsigned int size> requires plankton::validVector<T, size>
    inline plankton::Vec<T, size>& random(plankton::Vec<T, size>& dest, T lower, T upper) {
      if constexpr (std::is_integral_v<T>) {
        for (unsigned int i = 0; i < size; i++) {
          dest[i] = std::uniform_int_distribution<T>{lower, upper}(internal::engine);
        }
      } else {
        const T upperBoundClosed = std::nextafter(upper, std::numeric_limits<T>::max());
        for (unsigned int i = 0; i < size; i++) {
          dest[i] = std::uniform_real_distribution<T>{lower, upperBoundClosed}(internal::engine);
        }
      }

      return dest;
    }

    //Fill a vector with random values of a given type from the closed interval [0, upper]
    template <typename T, unsigned int size> requires plankton::validVector<T, size>
    inline plankton::Vec<T, size>& random(plankton::Vec<T, size>& dest, T upper) {
      return random(dest, T(0.0), upper);
    }

    //Fill a vector with random values of a given type from the closed interval [0, max]
    template <typename T, unsigned int size> requires plankton::validVector<T, size>
    inline plankton::Vec<T, size>& random(plankton::Vec<T, size>& dest) {
      return random(dest, std::numeric_limits<T>::max());
    }
  }
}

#endif
