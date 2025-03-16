include(FetchContent)

# --------------------------------------------------------------------

# Offline mode (uncomment next line to enable)
# set(FETCHCONTENT_FULLY_DISCONNECTED ON)

# set(FETCHCONTENT_QUIET OFF)

# --------------------------------------------------------------------

# Libraries

# --------------------------------------------------------------------

# fmt with println

project_log("FetchContent: fmt")

FetchContent_Declare(
        fmt
        GIT_REPOSITORY https://github.com/fmtlib/fmt.git
        GIT_TAG 10.2.1
)
FetchContent_MakeAvailable(fmt)

# --------------------------------------------------------------------

# Unique Function

project_log("FetchContent: function2")

FetchContent_Declare(
        function2
        GIT_REPOSITORY https://github.com/Naios/function2.git
        GIT_TAG 4.2.2
)
FetchContent_MakeAvailable(function2)

# --------------------------------------------------------------------

project_log("FetchContent: wheels")

FetchContent_Declare(
        wheels
        GIT_REPOSITORY https://gitlab.com/Lipovsky/wheels.git
        GIT_TAG 2aa145331ba280796cbb6d5f8ee47b8f06d96642
)
FetchContent_MakeAvailable(wheels)

# --------------------------------------------------------------------

project_log("FetchContent: sure-stack")

FetchContent_Declare(
        sure-stack
        GIT_REPOSITORY https://gitlab.com/Lipovsky/sure-stack.git
        GIT_TAG 1bad9977061efe7866cf986129dba326c39a888d
)
FetchContent_MakeAvailable(sure-stack)

# --------------------------------------------------------------------

project_log("FetchContent: sure")

FetchContent_Declare(
        sure
        GIT_REPOSITORY https://gitlab.com/Lipovsky/sure.git
        GIT_TAG 7a1349d7964fa474bc4d2ae879b477fb57be9a1a
)
FetchContent_MakeAvailable(sure)

# --------------------------------------------------------------------

project_log("FetchContent: futex_like")

FetchContent_Declare(
        futex_like
        GIT_REPOSITORY https://gitlab.com/Lipovsky/futex_like.git
        GIT_TAG 55810cd99c551fe98e2a835b1bec51ea383dad98
)
FetchContent_MakeAvailable(futex_like)

# --------------------------------------------------------------------

project_log("FetchContent: spin_wait")

FetchContent_Declare(
        spin_wait
        GIT_REPOSITORY https://gitlab.com/Lipovsky/spin_wait.git
        GIT_TAG 1c558bec396264c031213c37a48bca0e9dca16c5
)
FetchContent_MakeAvailable(spin_wait)

# --------------------------------------------------------------------

project_log("FetchContent: twist")

FetchContent_Declare(
        twist
        GIT_REPOSITORY https://gitlab.com/Lipovsky/twist.git
        GIT_TAG e71ce959008bb61b40b2bae47c374a56ede1b90f
)
FetchContent_MakeAvailable(twist)

# --------------------------------------------------------------------

project_log("FetchContent: vvv")

FetchContent_Declare(
        vvv
        GIT_REPOSITORY https://gitlab.com/Lipovsky/vvv.git
        GIT_TAG 3c55d2675c152c1b06461fb6cac569a9d6ff70aa
)
FetchContent_MakeAvailable(vvv)


# --------------------------------------------------------------------

project_log("FetchContent: tinyfiber")

FetchContent_Declare(
        tinyfiber
        GIT_REPOSITORY https://gitlab.com/Lipovsky/tinyfiber.git
        GIT_TAG cc8ba1e98780685599d86869cfc7d93bc0b83c26
)
FetchContent_MakeAvailable(tinyfiber)

# --------------------------------------------------------------------

# Memory allocation

if((CMAKE_BUILD_TYPE MATCHES Release) AND NOT TWIST_FAULTY)
    project_log("FetchContent: mimalloc")

    FetchContent_Declare(
            mimalloc
            GIT_REPOSITORY https://github.com/microsoft/mimalloc
            GIT_TAG master
    )
    FetchContent_MakeAvailable(mimalloc)

endif()
