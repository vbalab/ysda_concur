begin_task()

add_task_library(exe)

add_task_playground(play)

# Tests

## Future

add_task_test(future_unit_tests tests/future/unit.cpp)
add_task_test(future_sim_tests tests/future/sim.cpp)

end_task()
