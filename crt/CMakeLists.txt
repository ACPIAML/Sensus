add_library(minicrt STATIC 
    startup.cpp
)


add_library(Sensus::minicrt ALIAS minicrt)

target_link_libraries(minicrt PUBLIC Sensus::runtime)
link_libraries(minicrt)
