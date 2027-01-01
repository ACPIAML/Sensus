# stupid

# for some reason, stupid build system keeps using /subsystem:console
set(CMAKE_C_CREATE_CONSOLE_EXE "/SUBSYSTEM:WINDOWSCE,7.00")
set(CMAKE_C_CREATE_WIN32_EXE "/SUBSYSTEM:WINDOWSCE,7.00")
set(CMAKE_CXX_CREATE_CONSOLE_EXE "/SUBSYSTEM:WINDOWSCE,7.00")
set(CMAKE_CXX_CREATE_WIN32_EXE "/SUBSYSTEM:WINDOWSCE,7.00")


set(CE_LIB_DIR "${CE_SDK}/public/common/exp/lib/ARMV7/retail")
set(CMAKE_C_STANDARD_LIBRARIES_INIT "\"${CE_LIB_DIR}/coredll.lib\"")
set(CMAKE_CXX_STANDARD_LIBRARIES_INIT "\"${CE_LIB_DIR}/coredll.lib\"")


set(CMAKE_C_LINK_EXECUTABLE
    "<CMAKE_LINKER> /nologo <OBJECTS> /out:<TARGET> <LINK_FLAGS> <LINK_LIBRARIES>")

set(CMAKE_CXX_LINK_EXECUTABLE
    "<CMAKE_LINKER> /nologo <OBJECTS> /out:<TARGET> <LINK_FLAGS> <LINK_LIBRARIES>")

# same for DLLs, otherwise CMake wants to add a manifest and makes them for normal Windows
foreach(_LANG C CXX)
    set(CMAKE_${_LANG}_CREATE_SHARED_LIBRARY
        "<CMAKE_LINKER> /nologo <OBJECTS> /out:<TARGET> /implib:<TARGET_IMPLIB> /dll /SUBSYSTEM:WINDOWSCE,7.00 <LINK_FLAGS> <LINK_LIBRARIES>")
    set(CMAKE_${_LANG}_CREATE_SHARED_MODULE "${CMAKE_${_LANG}_CREATE_SHARED_LIBRARY}")
endforeach()

# a new build folder gets its flags from _INIT, an existing one has them cached already
string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS_INIT "${CMAKE_CXX_FLAGS_INIT}")
if (DEFINED CMAKE_CXX_FLAGS)
    string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
endif()
add_compile_options(/GR-)
