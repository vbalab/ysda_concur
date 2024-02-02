#pragma once

#include <stdint.h>

////////////////////////////////////////////////////////////////////////////////

using AtomicValue = int64_t;
using AtomicStorage = volatile int64_t;

////////////////////////////////////////////////////////////////////////////////

// Atomic operations

// Atomically loads and returns the current value of the atomic variable
extern "C" AtomicValue AtomicLoad(AtomicStorage* loc);

// Atomically stores 'value' to memory location 'loc'
extern "C" void AtomicStore(AtomicStorage* loc, AtomicValue value);

// Atomically replaces content of memory location `loc` with `value`,
// returns content of the location before the call
extern "C" AtomicValue AtomicExchange(AtomicStorage* loc, AtomicValue value);
