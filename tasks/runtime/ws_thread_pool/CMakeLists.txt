begin_task()

# Library
add_task_library(exe)

# Playground
add_task_playground(play)

# Workloads
add_task_dir_target(workloads workloads)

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

add_task_test(runtime_thread_pool_load_balancing_random_tests tests/runtime/thread_pool/load_balancing/random.cpp)
add_task_test(runtime_thread_pool_load_balancing_random2_tests tests/runtime/thread_pool/load_balancing/random2.cpp)

# Runtime / RunLoop
add_task_test(runtime_run_loop_unit_tests tests/runtime/run_loop/unit.cpp)
add_task_test(runtime_run_loop_intrusive_tests tests/runtime/run_loop/intrusive.cpp)
add_task_test(runtime_run_loop_sane_tests tests/runtime/run_loop/sane.cpp)
add_task_test(runtime_run_loop_alloc_tests tests/runtime/run_loop/alloc.cpp)

# Fibers

# Fiber / Sched
add_task_test(fiber_runtime_thread_pool_unit_tests tests/fiber/sched/thread_pool/unit.cpp)
add_task_test(fiber_runtime_run_loop_unit_tests tests/fiber/sched/run_loop/unit.cpp)
add_task_test(fiber_runtime_run_loop_sync_tests tests/fiber/sched/run_loop/sync.cpp)

# Fiber / Sync / Event

add_task_test(fiber_sync_event_unit_tests tests/fiber/sync/event/unit.cpp)
add_task_test(fiber_sync_event_random_tests tests/fiber/sync/event/random.cpp)
add_task_test(fiber_sync_event_stress_tests tests/fiber/sync/event/stress.cpp)

add_task_test(fiber_sync_event_storage_random_tests tests/fiber/sync/event/storage/random.cpp)
add_task_test(fiber_sync_event_storage_stress_tests tests/fiber/sync/event/storage/stress.cpp)

# Fiber / Sync / Mutex

add_task_test(fiber_sync_mutex_unit_tests tests/fiber/sync/mutex/unit.cpp)
add_task_test(fiber_sync_mutex_random_tests tests/fiber/sync/mutex/random.cpp)
add_task_test(fiber_sync_mutex_stress_tests tests/fiber/sync/mutex/stress.cpp)

# Fiber / Sync / WaitGroup

add_task_test(fiber_sync_wait_group_unit_tests tests/fiber/sync/wait_group/unit.cpp)
add_task_test(fiber_sync_wait_group_random_tests tests/fiber/sync/wait_group/random.cpp)
add_task_test(fiber_sync_wait_group_stress_tests tests/fiber/sync/wait_group/stress.cpp)

add_task_test(fiber_sync_wait_group_storage_random_tests tests/fiber/sync/wait_group/storage/random.cpp)
add_task_test(fiber_sync_wait_group_storage_stress_tests tests/fiber/sync/wait_group/storage/stress.cpp)

# Fiber / Sync / Channel

add_task_test(fiber_sync_buffered_channel_unit_tests tests/fiber/sync/channel/buffered/unit.cpp)
add_task_test(fiber_sync_buffered_channel_random_tests tests/fiber/sync/channel/buffered/random.cpp)
add_task_test(fiber_sync_buffered_channel_stress_tests tests/fiber/sync/channel/buffered/stress.cpp)

end_task()
