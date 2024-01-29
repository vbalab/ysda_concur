#pragma once

#include <cstdint>

////////////////////////////////////////////////////////////////////////////////

using Value = std::int64_t;
using AtomicStorage = volatile std::int64_t;

////////////////////////////////////////////////////////////////////////////////

// Atomic operations

// Atomically loads and returns the current value of the atomic variable
extern "C" Value AtomicLoad(AtomicStorage* loc);

// Atomically stores 'value' to memory location 'loc'
extern "C" void AtomicStore(AtomicStorage* loc, Value value);

// Atomically replaces content of memory location `loc` with `value`,
// returns content of the location before the call
extern "C" Value AtomicExchange(AtomicStorage* loc, Value value);
