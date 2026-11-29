cmake_minimum_required(VERSION 3.14)
project(FileOrganizer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Установка флагов компиляции для C++20
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /std:c++20")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")
    # Статическая линковка для MinGW/Clang (чтобы не требовать внешние DLL)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
endif()

# Добавляем исполняемый файл для основной программы
add_executable(file_organizer
    src/main.cpp
    src/Organizer.cpp
)

# Установка включаемых директорий
target_include_directories(file_organizer PRIVATE include)

# --- Оконный интерфейс (Win32 GUI) ---
add_executable(gui_organizer WIN32
    src/gui_main.cpp
    src/Organizer.cpp
)
target_include_directories(gui_organizer PRIVATE include)
if(WIN32)
    # Системные библиотеки для окна, диалога выбора папки и списка.
    target_link_libraries(gui_organizer PRIVATE comdlg32 ole32 shell32 user32 gdi32)
endif()

# Добавляем тесты
enable_testing()

add_executable(test_organizer tests/test_organizer.cpp src/Organizer.cpp)
target_include_directories(test_organizer PRIVATE include)
add_test(NAME test_organizer COMMAND test_organizer)

# Настройка целей для запуска тестов
add_custom_target(run_tests
    COMMAND test_organizer
    DEPENDS test_organizer
    COMMENT "Запуск unit-тестов"
)