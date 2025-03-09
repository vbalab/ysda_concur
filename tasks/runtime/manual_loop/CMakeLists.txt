begin_task()

# Library
add_task_library(exe)

# Playground
add_task_playground(play)

# Tests

# Thread / WaitGroup
add_task_test(thread_wait_group_unit_tests tests/thread/wait_group/unit.cpp)
add_task_test(thread_wait_group_random_tests tests/thread/wait_group/random.cpp)
add_task_test(thread_wait_group_futex_tests tests/thread/wait_group/futex.cpp)
add_task_test(thread_wait_group_model_tests tests/thread/wait_group/model.cpp)
add_task_test(thread_wait_group_storage_tests tests/thread/wait_group/storage.cpp)

# Runtime / ThreadPool
add_task_test(runtime_thread_pool_unit_tests tests/runtime/thread_pool/unit.cpp)
add_task_test(runtime_thread_pool_random_tests tests/runtime/thread_pool/random.cpp)
add_task_test(runtime_thread_pool_stress_tests tests/runtime/thread_pool/stress.cpp)

# Runtime / ManualLoop
add_task_test(runtime_manual_loop_unit_tests tests/runtime/manual_loop/unit.cpp)
add_task_test(runtime_manual_loop_sane_tests tests/runtime/manual_loop/sane.cpp)

# Fibers
add_task_test(fiber_sched_thread_pool_unit_tests tests/fiber/sched/thread_pool/unit.cpp)
add_task_test(fiber_sched_manual_loop_unit_tests tests/fiber/sched/manual_loop/unit.cpp)
add_task_test(fiber_sched_manual_loop_sync_tests tests/fiber/sched/manual_loop/sync.cpp)

end_task()
