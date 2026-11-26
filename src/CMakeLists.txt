file(GLOB LOCAL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)
target_sources(gravity-lab PRIVATE ${LOCAL_SOURCES})
target_include_directories(gravity-lab PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(generic)
add_subdirectory(engine)