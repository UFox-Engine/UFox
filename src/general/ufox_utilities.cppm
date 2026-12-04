//
// Created by b-boy on 04.12.2026.
//
module;

#include <cassert>
#include <limits>
#include <type_traits>

export module ufox_utilities;

export namespace ufox::utilities {
  template<typename T>
  concept Arithmetic = std::is_arithmetic_v<T>;

  template <typename TargetType, typename SourceType>
          constexpr  TargetType CheckedCast( SourceType value ) {
    static_assert( sizeof( TargetType ) <= sizeof( SourceType ), "No need to cast from smaller to larger type!" );
    static_assert( std::numeric_limits<SourceType>::is_integer, "Only integer types supported!" );
    static_assert( !std::numeric_limits<SourceType>::is_signed, "Only unsigned types supported!" );
    static_assert( std::numeric_limits<TargetType>::is_integer, "Only integer types supported!" );
    static_assert( !std::numeric_limits<TargetType>::is_signed, "Only unsigned types supported!" );
    assert( value <= ( std::numeric_limits<TargetType>::max )() );
    return static_cast<TargetType>( value );
  }
}
