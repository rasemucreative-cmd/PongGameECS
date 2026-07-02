#ifndef __ENTITY_HPP__
#define __ENTITY_HPP__

#include <cstdint>
#include <limits>

using Entity = uint32_t;

constexpr Entity InvalidEntity =
   (std::numeric_limits<Entity>::max)();

#endif /* __ENTITY_HPP__ */
