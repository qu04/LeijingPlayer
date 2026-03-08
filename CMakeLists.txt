cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(LeijingPlayer)

# 指定使用 C++17 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 寻找我们刚才用 pacman 安装的第三方库
find_package(cpr REQUIRED)
find_package(nlohmann_json REQUIRED)

# 告诉 CMake 编译 main.cpp 生成一个叫 app.exe 的可执行文件
add_executable(app main.cpp)

# 将第三方网络库链接到我们的程序中
target_link_libraries(app PRIVATE cpr::cpr nlohmann_json::nlohmann_json)