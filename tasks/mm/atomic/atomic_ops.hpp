#pragma once

#include <cstdint>

////////////////////////////////////////////////////////////////////////////////

using Value = std::int64_t;
using Storage = volatile Value;

////////////////////////////////////////////////////////////////////////////////

// Atomic operations

// Load
// Atomically loads and returns the current value of the atomic variable

extern "C" Value AtomicLoadRelaxed(Storage* loc);
extern "C" Value AtomicLoadAcquire(Storage* loc);
extern "C" Value AtomicLoadSeqCst(Storage* loc);


// Store
// Atomically stores 'value' to memory location `loc`

extern "C" void AtomicStoreRelaxed(Storage* loc, Value value);
extern "C" void AtomicStoreRelease(Storage* loc, Value value);
extern "C" void AtomicStoreSeqCst(Storage* loc, Value value);

// Exchange
// Atomically replaces content of memory location `loc` with `value`,
// returns content of the location before the call

extern "C" Value AtomicExchangeSeqCst(Storage* loc, Value value);
