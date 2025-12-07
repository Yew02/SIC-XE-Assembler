cmake_minimum_required(VERSION 3.10)

# 設定項目名稱
project(SIC_Emulator)

# 設定C++標準
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 動態獲取所有 .cpp 文件
file(GLOB SRC_FILES "src/*.cpp")

# 添加可執行文件
add_executable(SIC_Emulator ${SRC_FILES})

# 包含頭文件目錄
target_include_directories(SIC_Emulator PRIVATE src)
