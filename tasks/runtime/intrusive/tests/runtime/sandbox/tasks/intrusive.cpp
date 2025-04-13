#include <exe/runtime/sandbox.hpp>
#include <exe/runtime/view/tasks.hpp>

#include <wheels/test/framework.hpp>

#include <fmt/core.h>

using namespace exe;  // NOLINT

TEST_SUITE(Sandbox) {
  SIMPLE_TEST(IntrusiveTask) {
    runtime::Sandbox sandbox;

    bool flag = false;

    class SetFlag : public runtime::task::TaskBase {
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

      runtime::Tasks(sandbox).Submit(&set);

      ASSERT_TRUE(sandbox.RunNextTask());
    }

    ASSERT_TRUE(flag);
  }
}

RUN_ALL_TESTS()
