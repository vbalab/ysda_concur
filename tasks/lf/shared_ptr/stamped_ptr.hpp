#pragma once

#include <twist/ed/std/atomic.hpp>

#include <cassert>

//////////////////////////////////////////////////////////////////////

// Notation:
// Raw pointer = T*
// Stamp - unsigned integer
// Stamped pointer = Raw Pointer + Stamp
// Packed stamped pointer = uintptr_t

//////////////////////////////////////////////////////////////////////

// StampedPtr = Raw pointer + Stamp

template <typename T>
struct StampedPtr {
  T* raw_ptr;
  uint64_t stamp;

  StampedPtr(T* p, uint64_t s)
      : raw_ptr(p),
        stamp(s) {
    //
  }

  T* operator->() const {
    return raw_ptr;
  }

  T& operator*() const {
    return *raw_ptr;
  }

  explicit operator bool() const {
    return raw_ptr != nullptr;
  }

  StampedPtr IncrementStamp() const {
    return StampedPtr{raw_ptr, stamp + 1};
  }

  StampedPtr DecrementStamp() const {
    assert(stamp > 0);
    return StampedPtr{raw_ptr, stamp - 1};
  }
};

//////////////////////////////////////////////////////////////////////

template <typename T>
bool operator==(const StampedPtr<T>& lhs, const StampedPtr<T>& rhs) {
  return (lhs.raw_ptr == rhs.raw_ptr) && (lhs.stamp == rhs.stamp);
}

template <typename T>
bool operator!=(const StampedPtr<T>& lhs, const StampedPtr<T>& rhs) {
  return !(lhs == rhs);
}

//////////////////////////////////////////////////////////////////////

namespace detail {

template <typename T>
struct Packer {
  static const size_t kFreeBits = 16;
  static const size_t kFreeBitsShift = 64 - kFreeBits;
  static const uintptr_t kFreeBitsMask = (uintptr_t)((1 << kFreeBits) - 1)
                                         << kFreeBitsShift;

  static const uintptr_t kStampIncrement = (uintptr_t)1 << kFreeBitsShift;

  using PackedPtr = uintptr_t;

  static const size_t kMaxStamp = (1 << kFreeBits) - 1;

  static PackedPtr Pack(StampedPtr<T> stamped_ptr) {
    return ClearFreeBits((uintptr_t)stamped_ptr.raw_ptr) |
           (stamped_ptr.stamp << kFreeBitsShift);
  }

  static StampedPtr<T> Unpack(PackedPtr packed_ptr) {
    return {GetRawPointer(packed_ptr), GetStamp(packed_ptr)};
  }

 private:
  static int GetBit(uintptr_t mask, size_t index) {
    return (mask >> index) & 1;
  }

  static uintptr_t SetFreeBits(uintptr_t mask) {
    return mask | kFreeBitsMask;
  }

  static uintptr_t ClearFreeBits(uintptr_t mask) {
    return mask & ~kFreeBitsMask;
  }

  // https://en.wikipedia.org/wiki/X86-64#Canonical_form_addresses
  static uintptr_t ToCanonicalForm(uintptr_t ptr) {
    if (GetBit(ptr, 47) != 0) {
      return SetFreeBits(ptr);
    } else {
      return ClearFreeBits(ptr);
    }
  }

  static uint64_t GetStamp(PackedPtr packed_ptr) {
    return packed_ptr >> kFreeBitsShift;
  }

  static T* GetRawPointer(PackedPtr packed_ptr) {
    return (T*)ToCanonicalForm(packed_ptr);
  }
};

}  // namespace detail

//////////////////////////////////////////////////////////////////////

// 48-bit pointer + 16-bit stamp packed into single 64-bit word

// Usage:

// asp.Store({raw_ptr, 42});
// auto ptr = asp.Load();
// if (asp) { ... }
// asp->Foo();
// asp.CompareExchangeWeak(expected_stamped_ptr, {raw_ptr, 42});

template <typename T>
class AtomicStampedPtr {
  using Packer = detail::Packer<T>;
  using PackedPtr = typename Packer::PackedPtr;

 public:
  static const size_t kMaxStamp = Packer::kMaxStamp;

 public:
  explicit AtomicStampedPtr(StampedPtr<T> stamped_ptr)
      : packed_ptr_(Pack(stamped_ptr)) {
  }

  void Store(StampedPtr<T> stamped_ptr,
             std::memory_order mo = std::memory_order::seq_cst) {
    packed_ptr_.store(Pack(stamped_ptr), mo);
  }

  StampedPtr<T> Load(std::memory_order mo = std::memory_order::seq_cst) const {
    return Unpack(packed_ptr_.load(mo));
  }

  StampedPtr<T> Exchange(StampedPtr<T> target,
                         std::memory_order mo = std::memory_order::seq_cst) {
    PackedPtr old = packed_ptr_.exchange(Pack(target), mo);
    return Unpack(old);
  }

  StampedPtr<T> FetchIncrementStamp(
      std::memory_order mo = std::memory_order::seq_cst) {
    return Unpack(packed_ptr_.fetch_add(Packer::kStampIncrement, mo));
  }

  bool CompareExchangeWeak(StampedPtr<T>& expected, StampedPtr<T> desired,
                           std::memory_order success,
                           std::memory_order failure) {
    PackedPtr expected_packed = Pack(expected);
    bool succeeded = packed_ptr_.compare_exchange_weak(
        expected_packed, Pack(desired), success, failure);
    if (!succeeded) {
      expected = Unpack(expected_packed);
    }
    return succeeded;
  }

  bool CompareExchangeWeak(StampedPtr<T>& expected, StampedPtr<T> desired,
                           std::memory_order mo = std::memory_order::seq_cst) {
    return CompareExchangeWeak(expected, desired, mo, mo);
  }

 private:
  static PackedPtr Pack(StampedPtr<T> stamped_ptr) {
    return Packer::Pack(stamped_ptr);
  }

  static StampedPtr<T> Unpack(PackedPtr packed_ptr) {
    return Packer::Unpack(packed_ptr);
  }

 private:
  twist::ed::std::atomic<PackedPtr> packed_ptr_;
};
