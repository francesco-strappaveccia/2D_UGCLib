add_executable(dev_test
               main.cpp
               )

target_link_libraries(
        dev_test
        PRIVATE
        ugc_2d_lib
)

# Match parent C++20 setting and warning rigor
target_compile_features(dev_test PRIVATE cxx_std_20)
set_target_properties(dev_test PROPERTIES
        CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(dev_test PRIVATE /W4 /permissive-)
else()
    target_compile_options(dev_test PRIVATE -Wall -Wextra -Wpedantic)
endif()

#add_test(
#        NAME dev_test
#        COMMAND dev_test
#)

