#include "Organizer.h"
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    bool dry_run = false;
    std::filesystem::path folder_path;
    
    // Парсим аргументы командной строки
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--dry-run") {
            dry_run = true;
        } else {
            folder_path = arg;
        }
    }
    
    // Если не указан путь к папке, выводим Usage
    if (folder_path.empty()) {
        std::cout << "Использование: " << argv[0] 
                  << " [--dry-run] <путь_к_папке>" << std::endl;
        return 1;
    }
    
    Organizer organizer(dry_run);
    organizer.organize(folder_path);
    
    return 0;
}