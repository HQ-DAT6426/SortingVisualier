# ==============================================================================
# CÁC LỆNH CHẠY TRONG TERMINAL (tại thư mục gốc dự án SortingVisualizer):
#   1. Tạo thư mục build & cấu hình với Ninja (chế độ Debug):
#      cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
#
#   2. Biên dịch dự án:
#      cmake --build build
#
#   3. Chạy chương trình sau khi build:
#      .\build\SortingVisualizer.exe       (PowerShell / cmd trên Windows)
#      ./build/SortingVisualizer           (Linux / MSYS2 bash)
#
#   4. Làm sạch file build (khi cần build lại từ đầu):
#      cmake --build build --target clean
#      hoặc xóa hẳn thư mục "build" rồi chạy lại bước 1 & 2.
# ==============================================================================

# 1. Phiên bản CMake tối thiểu yêu cầu để chạy file này
cmake_minimum_required(VERSION 3.20)

# 2. Đặt tên dự án và khai báo dùng ngôn ngữ C++ (CXX)
project(SortingVisualizer LANGUAGES CXX)

# 3. Bắt buộc dùng chuẩn C++20 và báo lỗi nếu trình biên dịch không hỗ trợ
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. Tạo file thực thi SortingVisualizer và liệt kê TẤT CẢ file nguồn (.cpp)
#    -> KHI CÓ FILE .cpp MỚI: chỉ cần thêm đường dẫn file vào danh sách bên dưới
add_executable(SortingVisualizer
    test/main.cpp

    core/DataArray.cpp
    core/BubbleSort.cpp
    core/InsertionSort.cpp
    core/SelectionSort.cpp
    core/SimulationSession.cpp
    core/Step.cpp
    render/TopBar.cpp
    render/Canvas.cpp
    render/bubble_sort_visual.cpp
    render/insertion_sort_visual.cpp
    render/selection_sort_visual.cpp
    render/DataModal.cpp
)

# 5. Khai báo thư mục chứa file header (.hpp / .h) để viết #include "..." gọn hơn
#    -> KHI CÓ THƯ MỤC HEADER MỚI: thêm dòng tương ứng vào đây (ví dụ: include/algorithms)
target_include_directories(SortingVisualizer PRIVATE
    include
    # include/algorithms
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(lib_thirdty/raylib build_raylib)

target_link_libraries(SortingVisualizer PRIVATE raylib)

# 6. Bật các cờ cảnh báo để trình biên dịch nhắc sớm lỗi cú pháp/kiểu dữ liệu/biến thừa
#    -> KHI CẦN THÊM CỜ BIÊN DỊCH (như -O2 hoặc -Werror): thêm vào đây
target_compile_options(SortingVisualizer PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)