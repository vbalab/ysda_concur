#include <wheels/test/framework.hpp>

#include "../function.hpp"

#include <vector>

TEST_SUITE(Function) {
  SIMPLE_TEST(JustWorks) {
    bool flag = false;

    Function f([&flag] {
      flag = true;
    });

    f();

    ASSERT_TRUE(flag);
  }

  SIMPLE_TEST(Step) {
    int count = 0;

    Function step([&count] {
      ++count;
    });

    step();
    ASSERT_EQ(count, 1);

    step();
    ASSERT_EQ(count, 2);
  }

  SIMPLE_TEST(Move) {
    bool flag = false;

    Function f([&flag] {
      flag = true;
    });

    Function g{std::move(f)};

    ASSERT_FALSE(flag);

    g();

    ASSERT_TRUE(flag);
  }

  SIMPLE_TEST(MoveAssignment) {
    bool flag = false;

    Function f([&flag] {
      flag = true;
    });

    Function g([] {});

    g = std::move(f);

    ASSERT_FALSE(flag);

    g();

    ASSERT_TRUE(flag);
  }

  SIMPLE_TEST(Vector) {
    std::vector<Function> tasks;

    int x = 1;
    int y = 2;
    int z = 3;

    tasks.emplace_back([x] {});
    tasks.emplace_back([x, y] {});
    tasks.emplace_back([x, y, z] {});

    for (auto& task : tasks) {
      task();
    }
  }
}