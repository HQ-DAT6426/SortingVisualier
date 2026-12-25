# Sorting Visualizer

Chương trình mô phỏng trực quan các thuật toán sắp xếp viết bằng **C++20** và **raylib**.

Người dùng có thể tạo mảng ngẫu nhiên với kích thước / giá trị tuỳ ý, chọn thuật toán, rồi chạy từng bước hoặc tự động để xem quá trình so sánh và đổi chỗ.

## Tính năng

- Mô phỏng trực quan **Bubble Sort**, **Selection Sort**, **Insertion Sort**
- Tạo mảng ngẫu nhiên với `Count`, `Min`, `Max` tuỳ chỉnh (modal **Choice Data**)
- Điều khiển: **Play / Pause**, **Reset**, **Step** (từng bước), **Algo** (chuyển thuật toán)
- Tô màu các ô đang được so sánh / đổi chỗ và trạng thái hoàn tất
- Cửa sổ có thể thay đổi kích thước (resizable)

> **Đang phát triển:** Quick Sort và Merge Sort đã có nút chọn nhưng chưa cài đặt phần sinh bước.

## Công nghệ sử dụng

- C++20
- [raylib](https://www.raylib.com/) (dùng cho đồ hoạ và cửa sổ)
- CMake (>= 3.20) + Ninja (khuyến nghị)

## Cấu trúc dự án

```
.
├── CMakeLists.txt
├── core/                # Logic thuật toán, dữ liệu, sinh các bước mô phỏng
│   ├── BubbleSort.cpp
│   ├── InsertionSort.cpp
│   ├── SelectionSort.cpp
│   ├── SimulationSession.cpp
│   ├── DataArray.cpp
│   └── Step.cpp
├── include/             # Khai báo header (.hpp)
├── render/              # Vẽ giao diện: TopBar, Canvas, DataModal, từng thuật toán
├── test/
│   └── main.cpp         # Điểm vào chương trình (vòng lặp chính)
└── lib_thirdty/
    └── raylib/          # Thư viện bên thứ ba (không đưa lên git, xem bên dưới)
```

## Cài đặt và chạy

### Yêu cầu

- Trình biên dịch hỗ trợ **C++20** (GCC, Clang hoặc MSVC)
- **CMake >= 3.20**
- **Ninja** (tuỳ chọn, có thể dùng generator mặc định)

### 1. Clone dự án

```bash
git clone <URL-repo-cua-ban>
cd AlgorithmVisualizer
```

### 2. Tải raylib vào `lib_thirdty/raylib`

Thư mục `lib_thirdty/raylib/` đã được thêm vào `.gitignore` để repo gọn nhẹ. Hãy clone raylib vào đúng vị trí mà `CMakeLists.txt` mong đợi:

```bash
git clone --depth 1 https://github.com/raysan5/raylib.git lib_thirdty/raylib
```

### 3. Build

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

### 4. Chạy

```bash
./build/SortingVisualizer        # Linux / macOS
.\build\SortingVisualizer.exe    # Windows (PowerShell / cmd)
```

### Build lại từ đầu

```bash
cmake --build build --target clean
# hoặc xoá thư mục build rồi chạy lại bước 3
```

## Hướng dẫn sử dụng

| Nút | Chức năng |
| --- | --- |
| **Play / Pause** | Bắt đầu / tạm dừng mô phỏng tự động |
| **Reset** | Đưa mảng về trạng thái ban đầu |
| **Step** | Thực hiện một bước tiếp theo |
| **Algo** | Chuyển sang thuật toán kế tiếp |
| **Choice Data** | Mở bảng tuỳ chỉnh dữ liệu |

Trong bảng **Choice Data**:
- Dùng `-` / `+` để chỉnh `Count`, `Min`, `Max`
- **Apply** (hoặc `Enter`): tạo mảng mới
- **Cancel** (hoặc `Esc`): đóng bảng

## Đóng góp

1. Fork dự án
2. Tạo nhánh mới: `git checkout -b feature/ten-tinh-nang`
3. Commit: `git commit -m "Mô tả thay đổi"`
4. Push nhánh và mở Pull Request

Khi thêm file `.cpp` mới, nhớ khai báo vào `add_executable(...)` trong `CMakeLists.txt`.

## Giấy phép

Dự án hiện chưa có giấy phép riêng. Thư viện [raylib](https://github.com/raysan5/raylib) đi kèm thuộc giấy phép zlib.
