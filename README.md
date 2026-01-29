# Mô phỏng Hoàng Thành Thăng Long 3D (OpenGL/C++)

## 1. Mục tiêu thực hiện
Mục tiêu của dự án là xây dựng một ứng dụng mô phỏng 3D di tích **Hoàng Thành Thăng Long** bằng ngôn ngữ C++ và thư viện đồ họa OpenGL. 
Dự án tập trung vào việc:
- Tái hiện kiến trúc cổ kính 
- Áp dụng các kỹ thuật đồ họa máy tính (Chiếu sáng, Đổ bóng, Texture).
- Xây dựng môi trường sống động với chu kỳ ngày đêm, thời tiết và nhân vật AI.
- Tạo trải nghiệm người dùng tương tác qua góc nhìn thứ nhất (FPV).

## 2. Triển khai thực tế (Các nhiệm vụ đã hoàn thành)
Quá trình phát triển đã đi qua các giai đoạn:

1.  **Xây dựng Cơ sở Hạ tầng (Core Framework)**:
    - Thiết lập cửa sổ GLFW, quản lý ngữ cảnh OpenGL.
    - Xây dựng hệ thống Camera (FPS style).
    - Tích hợp thư viện toán học GLM và tải texture (stb_image).

2.  **Dựng hình & Kiến trúc (Modeling)**:
    - Xây dựng lớp `Mesh` và `Primitives` để tạo hình khối cơ bản (Hộp, Cầu, Trụ, Kim tự tháp cụt).
    - Dựng mô hình **Hoàng Thành** chi tiết: Tường bao, Cổng thành, Lầu ngũ môn, Cung điện, Cầu thang đá.
    - Dựng các đối tượng phụ: Cột cờ (cờ bay theo gió), Cây cối (ngẫu nhiên hóa), Đèn lồng.

3.  **Hệ thống Rendering & Shader**:
    - Viết Shader GLSL cho mô hình chiếu sáng Phong.
    - Thực hiện **Shadow Mapping** (Đổ bóng thời gian thực) với 2 pass rendering.
    - Cài đặt hệ thống ánh sáng động (Mặt trời/Mặt trăng quay quanh cảnh).

4.  **Logic & Tương tác (Game Logic)**:
    - Tạo nhân vật (**Person/Player**) với hệ thống Animation cơ bản (tay chân chuyển động).
    - Xây dựng hệ thống **InputController** tách biệt để xử lý bàn phím/chuột.
    - Cài đặt **Collision Detection** (Phát hiện va chạm) giữa người chơi và môi trường (tường, cây, hồ).
    - Lập trình AI đơn giản cho NPC (Người dân) tự tìm đường và tránh vật cản.

5.  **Hiệu ứng & Môi trường**:
    - Chu kỳ **Ngày/Đêm** (60 giây): Thay đổi màu trời, ánh sáng, bật tắt đèn lồng.
    - Hệ thống **Thời tiết**: Mưa ngẫu nhiên với hiệu ứng hạt (Particles).

## 3. Hướng dẫn chạy chương trình

### Yêu cầu hệ thống
- Hệ điều hành: Windows (đã cấu hình cho MinGW).
- Trình biên dịch: `g++` (hỗ trợ C++11 trở lên).
- Công cụ build: `make`.
- Thư viện đi kèm (đã có sẵn trong project): GLFW, GLAD, GLM.

### Cách Build và Run
Mở terminal (PowerShell hoặc CMD) tại thư mục gốc của dự án:

1.  **Biên dịch (Build)**:
    ```bash
    make
    ```
    Lệnh này sẽ tạo ra file `HoangThanh.exe`.

2.  **Chạy (Run)**:
    ```bash
    ./HoangThanh.exe
    ```
    Hoặc double-click vào file `HoangThanh.exe` trong thư mục.

3.  **Dọn dẹp (Clean)**:
    ```bash
    make clean
    ```

*Lưu ý: Ứng dụng đã được cấu hình ẩn cửa sổ Console khi chạy để trải nghiệm tốt hơn.*

## 4. Hướng dẫn sử dụng chương trình

### Điều khiển
Người dùng có thể chuyển đổi giữa 2 chế độ điều khiển bằng phím **`1`**.

| Phím | Chức năng | Chế độ áp dụng |
| :--- | :--- | :--- |
| **`1`** | Chuyển đổi chế độ: **Ghost Camera** (Bay tự do) <-> **Player** (Đi bộ) | Cả hai |
| **`N`** | Ẩn/Hiện con trỏ chuột | Cả hai |
| **`ESC`** | Thoát chương trình | Cả hai |
| **Chuột** | Xoay góc nhìn (Nhìn xung quanh) | Cả hai |
| **`W`, `A`, `S`, `D`** | Bay tự do (Lên/Xuống/Trái/Phải) | Ghost Mode |
| **Mũi tên** | Di chuyển nhân vật (Đi bộ trên mặt đất) | Player Mode |
| **`Space`** | Nhảy (Jump) | Player Mode |

### Mẹo trải nghiệm
- Sử dụng chế độ **Player** để đi dạo quanh sân rồng, leo lên cầu thang vào điện Kính Thiên.
- Chờ đợi để quan sát hoàng hôn và cảnh đêm với đèn lồng lung linh (mỗi chu kỳ khoảng 1 phút).
- Khi trời mưa, hãy quan sát bầu trời xám xịt và các hạt mưa rơi.

## 5. Các tính năng và đặc điểm nổi bật
- **Đồ họa**:
    - **Dynamic Shadows**: Bóng đổ chính xác theo vị trí mặt trời/mặt trăng.
    - **Multi-source Lighting**: Ánh sáng định hướng (Mặt trời) + Đèn điểm (24 đèn lồng ban đêm).
    - **Texture Mapping**: Sử dụng texture chất lượng cao cho đá, gỗ, mái ngói, cỏ.
- **Môi trường sống động**:
    - Cây cối được sinh ngẫu nhiên (Procedural generation).
    - Cờ bay phấp phới theo thuật toán sóng sin.
    - NPC đi lại ngẫu nhiên tạo cảm giác khu di tích có người tham quan.
- **Kỹ thuật**:
    - **Singleton Design**: `InputController` quản lý đầu vào tập trung.
    - **Modular Rendering**: Hàm `renderAllGeometry` thống nhất giúp code gọn và dễ bảo trì.
    - **Collision System**: Xử lý va chạm hình học (AABB vs Cylinder) đảm bảo nhân vật không đi xuyên tường.

## 6. Cấu trúc chương trình

Cấu trúc thư mục và vai trò các file chính:

```
HoangThanh/
├── main.cpp                 # Điểm khởi chạy (Entry point), Vòng lặp game, Setup
├── Makefile                 # Script biên dịch
├── core/                    # Các module lõi
│   ├── InputController.cpp  # Xử lý bàn phím/chuột
│   └── SceneRenderer.cpp    # Logic render cảnh (vẽ toàn bộ đối tượng)
├── models/                  # Xử lý dữ liệu 3D
│   ├── Mesh.cpp             # Quản lý Vertex, Buffer (VAO/VBO)
│   ├── Primitives.cpp       # Tạo hình khối cơ bản (Hộp, Cầu...)
│   └── Texture.cpp          # Load ảnh texture
├── objects/                 # Các đối tượng game cụ thể
│   ├── HoangThanh.cpp       # Kiến trúc Hoàng Thành (Wall, Gate, Palace)
│   ├── CotCo.cpp            # Cột cờ Hà Nội
│   ├── Person.cpp           # Nhân vật (Player & NPC)
│   ├── Tree.cpp             # Cây cối
│   └── Lantern.cpp          # Đèn lồng
├── rendering/               # Hỗ trợ render
│   └── Shader.cpp           # Biên dịch và quản lý GLSL Shader
├── shaders/                 # Mã nguồn Shader (GPU)
│   ├── basic.vs / .fs       # Shader chính (Lighting + Shadow)
│   └── shadow_depth.vs/.fs  # Shader tạo bóng (Depth map)
└── assets/textures/         # Tài nguyên hình ảnh (png, jpg)
```
