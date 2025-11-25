file(GLOB ENGINE_SOURCES src/*.cpp)
file(GLOB ENGINE_HEADERS include/*.h)

# --- Python module (PyBind11)
pybind11_add_module(myengine_cpp ${ENGINE_SOURCES} ${ENGINE_HEADERS})
target_include_directories(myengine_cpp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

find_package(OpenGL REQUIRED)
if (UNIX)
  target_link_libraries(myengine_cpp PRIVATE dl pthread)
endif()

# Copy shaders
file(COPY ../assets/shaders DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# --- C++ executable (normal program)
add_executable(engine_app src/main.cpp)
target_link_libraries(engine_app PRIVATE myengine_cpp OpenGL::GL)