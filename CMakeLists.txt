cmake_minimum_required(VERSION 3.21)

# ============================================================
#  改这一行：把 my_app 换成你的项目名（只能英文/数字/下划线）
# ============================================================
project(visionApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# OpenCV_DIR 已在系统环境变量里配置，这里不用写死路径
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

add_executable(visionApp
    main.cpp
    src/core/Frame.h
    src/core/IFrameSource.h
    src/core/FileSource.h
    src/core/FileSource.cpp
    src/core/FrameQueue.h
    src/core/DetectResult.h
    src/core/DefectDetector.h
    src/core/DefectDetector.cpp
    src/core/Calibration.h
    src/core/Calibration.cpp

)
target_include_directories(visionApp PRIVATE src ${OpenCV_INCLUDE_DIRS})
target_link_libraries(visionApp PRIVATE Qt6::Widgets ${OpenCV_LIBS})

# 编译产物统一放到 build 目录（避免污染源码目录）
set_target_properties(visionApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
