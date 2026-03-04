cmake_minimum_required(VERSION 3.10 FATAL_ERROR)
project(attendance_system)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Find Torch (LibTorch)
find_package(Torch REQUIRED)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${OpenCV_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/main.cpp
    src/Student.cpp
    src/AttendanceManager.cpp
    src/RiskAnalyzer.cpp
    src/FileManager.cpp
    src/EmbeddingManager.cpp
    src/FaceRecognizer.cpp
    src/FaceEnrollment.cpp
)

# Create executable
add_executable(attendance_system ${SOURCES})

# Link libraries
target_link_libraries(attendance_system ${OpenCV_LIBS} ${TORCH_LIBRARIES})

# Set directories for outputs (runtime dependencies and binaries)
set_target_properties(attendance_system PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
