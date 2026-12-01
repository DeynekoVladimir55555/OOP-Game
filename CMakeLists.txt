cmake_minimum_required(VERSION 3.12)
project(MyRobotGame CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ищем библиотеку, установленную в MSYS2
find_package(nlohmann_json REQUIRED)

set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_INCLUDES OFF)

# 1. Рекурсивно собираем все файлы .cpp из папки src и корня
file(GLOB ROOT_SRC "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
file(GLOB_RECURSE SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# 2. Создаем исполняемый файл (теперь включая main.cpp)
add_executable(MyProject ${ROOT_SRC} ${SRC_FILES}
    src/GameManager/GameFactory.cpp)

# 3. Указываем пути к заголовочным файлам, чтобы работал #include
target_include_directories(MyProject PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Level
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Level/Map
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Level/Team
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Loggers
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Units
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Visualisation
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GameManager
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GameManager/IOSystem
)

# Копируем config.json в папку, где собирается исполняемый файл
configure_file(${CMAKE_SOURCE_DIR}/src/GameManager/IOSystem/config.json ${CMAKE_BINARY_DIR}/config.json COPYONLY)



# 4. Привязываем библиотеку JSON к вашему проекту
target_link_libraries(MyProject PRIVATE nlohmann_json::nlohmann_json)