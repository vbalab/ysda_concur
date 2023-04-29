begin_task()

add_task_library(mm)

set_task_sources(
        lock_free_queue.hpp
        event_count.hpp)

# Tests
add_task_test(unit_tests tests/unit.cpp)
add_task_test(stress_tests tests/stress.cpp)
add_task_test(futex_tests tests/futex.cpp)

end_task()
