# MathLang

MathLang là ngôn ngữ lập trình lấy toán học làm trung tâm, triển khai bằng C++20. Bản 0.2.0 chuyển dự án từ trình tính biểu thức sang baseline có frontend, interpreter, compiler ARM64 và runtime riêng.

## Kiến trúc đã chọn

| Thành phần | Quyết định |
|---|---|
| Số học | Boost.Multiprecision cpp_dec_float_100, 100 chữ số thập phân |
| Kiến trúc đích | AArch64 / ARM64 |
| ABI | AAPCS64 |
| Hợp ngữ | File .smth chứa GNU AArch64 assembly thực |
| Runtime | Hybrid: mã native gọi thư viện runtime |
| Runtime ABI | C ABI, truyền con trỏ tới đối tượng Multiprecision |
| Target mặc định | aarch64-linux-android24 |
| Build | CMake + C++20 |

### Hybrid Runtime và độ chính xác

Compiler phát sinh mã AArch64 cho điều phối chương trình. Phép toán số học được thực hiện bởi thư viện native libmathlang_runtime dùng Boost.Multiprecision. Giá trị được truyền qua ABI dưới dạng con trỏ tới đối tượng runtime, không ép về double hoặc float 64-bit. Điều này giữ độ chính xác 100 chữ số thập phân của MathLang.

### Định dạng .smth

Đuôi .smth là quy ước tệp của MathLang, không phải một ISA tự chế. Nội dung file dùng cú pháp GNU AArch64 assembler: directive .arch armv8-a, thanh ghi AArch64 và lời gọi hàm theo AAPCS64. Clang Integrated Assembler đọc file này qua tùy chọn -x assembler. Vì vậy, .smth là hợp ngữ ARM64 thực, không phải pseudo-assembly.

## Pipeline

```text
.mth -> Lexer -> Parser -> AST -> Semantic
                              |       |
                              |       +-> Interpreter -> Hybrid Runtime
                              |
                              +-> ARM64 Code Generator -> .smth
                                                         |
                                                         v
                                               Clang Integrated Assembler
                                                         |
                                                         v
                                                        .o
                                                         |
                                                         v
                                         clang++ + libmathlang_runtime
                                                         |
                                                         v
                                                   ARM64 executable
```

## Cấu trúc thư mục

Tên và vị trí các file gốc được giữ nguyên. Module mới nằm trong các thư mục chuyên trách. Placeholder .gitkeep được thay bằng mã nguồn, ví dụ và bài test có phần mở rộng đúng.

```text
mathlang/
├── CMakeLists.txt
├── README.md
├── install.sh
├── mathlang.sh
├── include/mathlang/
│   ├── ast.hpp
│   ├── lexer.hpp
│   ├── parser.hpp
│   ├── math.hpp
│   ├── runtime.hpp
│   ├── semantic.hpp
│   ├── variables.hpp
│   ├── codegen/{assembly_generator.hpp,assembly_target.hpp,arm64_backend.hpp,source_mapping.hpp}
│   ├── assembler/{assembler.hpp,instruction.hpp,object_file.hpp}
│   └── runtime/{value.hpp,memory.hpp,math_runtime.hpp,io.hpp,error.hpp,execution.hpp,runtime_api.hpp}
├── src/
│   ├── ast.cpp
│   ├── lexer.cpp
│   ├── parser.cpp
│   ├── main.cpp
│   ├── math.cpp
│   ├── runtime.cpp
│   ├── semantic.cpp
│   ├── variables.cpp
│   ├── codegen/{assembly_generator.cpp,arm64_backend.cpp,source_mapping.cpp}
│   ├── assembler/{assembler.cpp,instruction.cpp,object_file.cpp}
│   └── runtime/{value.cpp,memory.cpp,math_runtime.cpp,io.cpp,error.cpp,execution.cpp,runtime_api.cpp}
├── tests/{lexer,parser,semantic,runtime,compiler}/
└── examples/{basic,mathematics,programs}/
```

## Build trên Termux / Android ARM64

```bash
pkg update
pkg install cmake clang make boost
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
ctest --test-dir build --output-on-failure
```

Cài executable, shared runtime và headers vào Termux prefix:

```bash
./install.sh
```

Với thiết bị RAM hạn chế, dùng -j2 hoặc -j1.

## Sử dụng

Chạy bằng interpreter:

```bash
./build/mathlang run examples/programs/variables.mth
```

Cách gọi cũ vẫn được hỗ trợ:

```bash
./build/mathlang examples/basic/hello.mth
```

Sinh hợp ngữ ARM64:

```bash
./build/mathlang compile examples/programs/variables.mth -o variables.smth
```

Hợp dịch thành object file:

```bash
./build/mathlang assemble variables.smth -o variables.o --target aarch64-linux-android24
```

Liên kết executable sau khi cài libmathlang_runtime:

```bash
clang++ variables.o -L"$PREFIX/lib" -lmathlang_runtime -Wl,-rpath,"$PREFIX/lib" -o variables
./variables
```

Assembler adapter gọi Clang thật để xác thực cú pháp và tạo object file. Nó không mô phỏng ARM64 trên CPU khác.

## Ví dụ

examples/programs/variables.mth:

```mth
A = 1;
B = 1;
C = A + B;
Print(C)
```

examples/mathematics/functions.mth:

```mth
radius = 5;
area = Pi() * radius ^ 2;
Print(area);
Print(Sqrt(81));
Print(Sin(Pi() / 2))
```

## Trạng thái tính năng

### Có mã triển khai trong baseline

- Lexer, parser biểu thức và chương trình nhiều câu lệnh.
- Gán biến số, Print(...), biểu thức độc lập và dấu chấm phẩy.
- Semantic analysis cho expression và program.
- Interpreter chạy chương trình nhiều câu lệnh.
- Math Core giữ Boost.Multiprecision 100 chữ số; runtime in tối đa 100 chữ số có nghĩa.
- Hybrid runtime: Value, memory arena, error state, math dispatch, I/O và C ABI.
- Code generator AArch64 cho các node AST hiện có.
- Assembler adapter gọi Clang để tạo object file .o.
- CTest cho lexer, parser, semantic, runtime và compiler; kiểm tra dùng điều kiện trả mã lỗi nên vẫn có hiệu lực ở Release.

### Chưa tuyên bố hoàn tất

- Chưa có if/while/for hoặc hàm do người dùng định nghĩa.
- Chưa có optimizer, register allocator hoặc DWARF.
- Source mapping hiện ghi chỉ số statement và dòng assembly, chưa phải ánh xạ từng token/dòng nguồn.
- Assembler cần Clang có target AArch64; bước link executable hiện dùng clang++ riêng.
- Chưa xác nhận build/test trên Benco V91 trong commit này.

## Nguyên tắc bảo trì

1. Không đổi tên hoặc di chuyển file hiện hữu nếu chưa được yêu cầu.
2. Mọi thay đổi kiến trúc phải cập nhật README.md trong cùng commit.
3. Không giữ .gitkeep làm placeholder khi có thể thêm file thực.
4. Không hạ math::Number về double/float trong đường Multiprecision.
5. Assembly phải theo AArch64 ISA và AAPCS64.
6. Bảo toàn Math Core nếu chưa có test chứng minh cần sửa.

## Changelog — 0.2.0

- Nối parser chương trình nhiều câu lệnh với interpreter.
- Thêm Hybrid Runtime và C ABI cho mã native.
- Thêm ARM64 code generator và .smth theo GNU AArch64 assembly.
- Thêm Clang assembler adapter, CTest và ví dụ.
- Viết lại README theo kiến trúc mới.
