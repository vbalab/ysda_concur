#include <exe/runtime/sandbox.hpp>
#include <exe/runtime/view/timers.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

using namespace std::chrono_literals;  // NOLINT

TEST_SUITE(Sandbox) {
  SIMPLE_TEST(IntrusiveTimer) {
    runtime::Sandbox sandbox;

    bool flag = false;

    class SetFlag : public runtime::timer::TimerBase {
     public:
      explicit SetFlag(bool& flag)
          : flag_(flag) {
      }

      void Run() noexcept override {
        flag_ = true;
      }

     private:
      bool& flag_;
    };

    {
      SetFlag set{flag};

      runtime::Timers(sandbox).Submit(1s, &set);

      ASSERT_FALSE(flag);
      ASSERT_FALSE(sandbox.RunNextTask());

      ASSERT_EQ(sandbox.AdvanceClockBy(1s), 1);
      ASSERT_FALSE(flag);

      ASSERT_TRUE(sandbox.RunNextTask());
    }

    ASSERT_TRUE(flag);
  }
}

RUN_ALL_TESTS()
