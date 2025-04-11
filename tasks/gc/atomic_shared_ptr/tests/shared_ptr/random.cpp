#include <gc/shared_ptr.hpp>

#include <twist/ed/std/thread.hpp>

#include <course/test/twist.hpp>

#include <twist/assist/shared.hpp>

#include <twist/test/body/assert.hpp>
#include <twist/test/body/lock_free.hpp>

static_assert(twist::build::kIsolatedSim);

using namespace gc;  // NOLINT

TEST_SUITE(RandomizeAtomicSharedPtr) {
  TWIST_RANDOMIZE(Race, 5s) {
    using SharedInt = twist::assist::Shared<int>;

    // Init

    AtomicSharedPtr<SharedInt> asp;

    asp.Store(MakeShared<SharedInt>(1));

    // Concurrent

    twist::ed::std::thread reader([&] {
      twist::test::body::LockFreeScope lf;

      auto sp = asp.Load();

      twist::test::body::Progress();

      TWIST_TEST_ASSERT(sp, "Expected non-null pointer");

      int v = sp->Read();  // Happens-before checking

      TWIST_TEST_ASSERT(v == 1 || v == 2, "Unexpected value");
    });


    twist::ed::std::thread writer([&] {
      twist::test::body::LockFreeScope lf;

      asp.Store(MakeShared<SharedInt>(2));
      twist::test::body::Progress();
    });

    reader.join();
    writer.join();
  }
}

RUN_ALL_TESTS()
