本项目包含：
1. BinarySerialization：支持C++基础类型、STL容器、std::pair等、智能指针结构等的二进制序列化与反序列化。
2. XML序列化：支持C++基础类型、std::string、STL容器、std::pair等、自定义结构体等的XML序列化与反序列化，基于tinyxml2实现。

目录结构说明：
- BinarySerialization.cpp / BinarySerialization.h   二进制序列化主程序与接口
- xml.cpp / xml.h                                   XML序列化主程序与接口
- tinyxml2.cpp / tinyxml2.h                         tinyxml2库源码
- CMakeLists.txt                                    CMake工程文件
- Readme.txt                                        本说明文件

依赖环境：
- C++17 或以上
- CMake 3.10 或以上
- 支持标准C++和STL的编译器（如 MSVC、g++、clang）
- 无需额外安装第三方库，tinyxml2已包含源码

编译方法（推荐使用CMake）：
1. 清理旧构建（可选）：
   删除 build 目录（如果存在）

2. 生成工程文件：
   打开终端，进入 Final_project 目录，执行：
   cmake -S . -B build

3. 编译生成可执行文件：
   cmake --build build

4. 可执行文件位置：
   build/Debug 目录下会生成两个可执行文件：
   - BinarySerialization.exe
   - xml.exe

运行方法：
- 运行 BinarySerialization.exe 进行二进制序列化测试
- 运行 xml.exe 进行XML序列化测试
