#ifndef PLANKTONVISIBILITY
#define PLANKTONVISIBILITY

#if __has_attribute(visibility)
  #define PLANKTON_EXPOSED __attribute__((visibility("default")))
  #define PLANKTON_INTERNAL __attribute__((visibility("hidden")))
#elif __has_cpp_attribute(gnu::visibility)
  #define PLANKTON_EXPOSED [[gnu::visibility("default")]]
  #define PLANKTON_INTERNAL [[gnu::visibility("hidden")]]
#else
  #define PLANKTON_EXPOSED
  #define PLANKTON_INTERNAL
  #error "Can't control symbol visibility, expect problems"
#endif

#endif
