begin_task()

# Library
add_task_library(exe)

# Playground
add_task_playground(play)

# Tests

# Thread

## WaitGroup

add_task_test(thread_wait_group_unit_tests tests/thread/wait_group/unit.cpp)
add_task_test(thread_wait_group_random_tests tests/thread/wait_group/random.cpp)
add_task_test(thread_wait_group_futex_tests tests/thread/wait_group/futex.cpp)
add_task_test(thread_wait_group_model_tests tests/thread/wait_group/model.cpp)
add_task_test(thread_wait_group_storage_tests tests/thread/wait_group/storage.cpp)

# Runtime

## Sandbox

### Tasks

add_task_test(runtime_sandbox_tasks_unit_tests tests/runtime/sandbox/tasks/unit.cpp)
add_task_test(runtime_sandbox_tasks_intrusive_tests tests/runtime/sandbox/tasks/intrusive.cpp)
add_task_test(runtime_sandbox_tasks_alloc_tests tests/runtime/sandbox/tasks/alloc.cpp)

### Timers

add_task_test(runtime_sandbox_timers_unit_tests tests/runtime/sandbox/timers/unit.cpp)
add_task_test(runtime_sandbox_timers_intrusive_tests tests/runtime/sandbox/timers/intrusive.cpp)

## MultiThread

### Tasks

add_task_test(runtime_multi_thread_tasks_unit_tests tests/runtime/multi_thread/tasks/unit.cpp)
add_task_test(runtime_multi_thread_tasks_random_tests tests/runtime/multi_thread/tasks/random.cpp)
add_task_test(runtime_multi_thread_tasks_stress_tests tests/runtime/multi_thread/tasks/stress.cpp)
add_task_test(runtime_multi_thread_tasks_intrusive_tests tests/runtime/multi_thread/tasks/intrusive.cpp)
add_task_test(runtime_multi_thread_tasks_alloc_tests tests/runtime/multi_thread/tasks/alloc.cpp)

## SubmitTask

add_task_test(runtime_submit_task_alloc_tests tests/runtime/submit_task/alloc.cpp)

### Timers

add_task_test(runtime_multi_thread_timers_unit_tests tests/runtime/multi_thread/timers/unit.cpp)
add_task_test(runtime_multi_thread_timers_random_tests tests/runtime/multi_thread/timers/random.cpp)
add_task_test(runtime_multi_thread_timers_stress_tests tests/runtime/multi_thread/timers/stress.cpp)
add_task_test(runtime_multi_thread_timers_intrusive_tests tests/runtime/multi_thread/timers/intrusive.cpp)

# Fibers

## Sched

### Yield

add_task_test(fiber_sched_yield_unit_tests tests/fiber/sched/yield/unit.cpp)
add_task_test(fiber_sched_yield_stress_tests tests/fiber/sched/yield/stress.cpp)
add_task_test(fiber_sched_yield_alloc_tests tests/fiber/sched/yield/alloc.cpp)

### SleepFor

add_task_test(fiber_sched_sleep_for_unit_tests tests/fiber/sched/sleep_for/unit.cpp)
add_task_test(fiber_sched_sleep_for_stress_tests tests/fiber/sched/sleep_for/stress.cpp)
add_task_test(fiber_sched_sleep_for_alloc_tests tests/fiber/sched/sleep_for/alloc.cpp)

end_task()
