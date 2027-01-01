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

if(MSVC)
    add_compile_options(/utf-8)
endif()

# ---- core：算法与数据层（不依赖 Qt），编成静态库 ----
add_library(visionCore STATIC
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
     src/core/Config.h
     src/core/Config.cpp
     src/core/MockSource.h
     src/core/MockSource.cpp
)
target_include_directories(visionCore PUBLIC src)
target_link_libraries(visionCore PUBLIC ${OpenCV_LIBS})

# ---- app：可执行文件（依赖 Qt） ----
add_executable(visionApp
    main.cpp
    src/app/DetectionWorker.h
    src/app/DetectionWorker.cpp
    src/app/DetectResultMeta.h
    config.ini
    src/app/MainWindow.h
    src/app/MainWindow.cpp
    src/app/ResultModel.h src/app/ResultModel.cpp

)
target_link_libraries(visionApp PRIVATE visionCore Qt6::Widgets)

# 编译产物统一放到 build 目录（避免污染源码目录）
set_target_properties(visionApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)


#
add_executable(visionTests
    src/tests/test_framequeue.cpp
)
target_link_libraries(visionTests PRIVATE visionCore)
set_target_properties(visionTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)