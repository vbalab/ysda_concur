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

add_task_test(runtime_sandbox_tasks_unit_tests tests/runtime/sandbox/tasks.cpp)
add_task_test(runtime_sandbox_timers_unit_tests tests/runtime/sandbox/timers.cpp)

## MultiThread

### Tasks

add_task_test(runtime_multi_thread_tasks_unit_tests tests/runtime/multi_thread/tasks/unit.cpp)
add_task_test(runtime_multi_thread_tasks_random_tests tests/runtime/multi_thread/tasks/random.cpp)
add_task_test(runtime_multi_thread_tasks_stress_tests tests/runtime/multi_thread/tasks/stress.cpp)

#### Load balancing

add_task_test(runtime_multi_thread_tasks_load_balancing_1_tests tests/runtime/multi_thread/tasks/load_balancing/sim1.cpp)
add_task_test(runtime_multi_thread_tasks_load_balancing_2_tests tests/runtime/multi_thread/tasks/load_balancing/sim2.cpp)

#### Parking

add_task_test(runtime_multi_thread_tasks_parking_1_tests tests/runtime/multi_thread/tasks/parking/sim1.cpp)

### Timers

add_task_test(runtime_multi_thread_timers_unit_tests tests/runtime/multi_thread/timers/unit.cpp)
add_task_test(runtime_multi_thread_timers_random_tests tests/runtime/multi_thread/timers/random.cpp)
add_task_test(runtime_multi_thread_timers_stress_tests tests/runtime/multi_thread/timers/stress.cpp)

## RunLoop

add_task_test(runtime_run_loop_unit_tests tests/runtime/run_loop/unit.cpp)
add_task_test(runtime_run_loop_intrusive_tests tests/runtime/run_loop/intrusive.cpp)
add_task_test(runtime_run_loop_random_tests tests/runtime/run_loop/random.cpp)
add_task_test(runtime_run_loop_stress_tests tests/runtime/run_loop/stress.cpp)
add_task_test(runtime_run_loop_sim_tests tests/runtime/run_loop/sim.cpp)

# Fibers

## Sched

### Yield

add_task_test(fiber_sched_yield_unit_tests tests/fiber/sched/yield/unit.cpp)
add_task_test(fiber_sched_yield_stress_tests tests/fiber/sched/yield/stress.cpp)

### SleepFor

add_task_test(fiber_sched_sleep_for_unit_tests tests/fiber/sched/sleep_for/unit.cpp)
add_task_test(fiber_sched_sleep_for_stress_tests tests/fiber/sched/sleep_for/stress.cpp)

end_task()
