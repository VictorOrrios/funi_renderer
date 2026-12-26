file(GLOB_RECURSE SANDBOX_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/*.h
)

add_executable(sandbox
    ${SANDBOX_SOURCES}
)

target_link_libraries(sandbox PRIVATE funi)

target_include_directories(sandbox
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)
