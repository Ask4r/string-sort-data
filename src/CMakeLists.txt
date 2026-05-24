project(cpp_tmp)

set(MODULE_FILES
    StringGenerator.cppm
    StringSortTester.cppm
    sort.cppm;
)
set(IMPL_FILES
    main.cpp
)

add_executable(main_run)

target_sources(main_run
    PRIVATE ${IMPL_FILES}
    PUBLIC FILE_SET CXX_MODULES FILES ${MODULE_FILES}
)

