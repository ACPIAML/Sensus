add_subdirectory("debug")
add_subdirectory("qt")
add_subdirectory("notifications")

# not in the repository, see .gitignore
foreach(SAMPLE internet window explorer dim dimimage)
    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${SAMPLE}/CMakeLists.txt")
        add_subdirectory("${SAMPLE}")
    endif()
endforeach()
