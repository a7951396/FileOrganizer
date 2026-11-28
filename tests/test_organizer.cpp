#include <cassert>
#include <iostream>
#include <string>
#include "../include/Organizer.h"

void testGetCategoryForExtension() {
    Organizer organizer;
    
    // Проверяем категории для известных расширений
    assert(organizer.getCategoryForExtension(".jpg") == "Images");
    assert(organizer.getCategoryForExtension(".jpeg") == "Images");
    assert(organizer.getCategoryForExtension(".png") == "Images");
    assert(organizer.getCategoryForExtension(".pdf") == "Documents");
    assert(organizer.getCategoryForExtension(".docx") == "Documents");
    assert(organizer.getCategoryForExtension(".txt") == "Documents");
    assert(organizer.getCategoryForExtension(".zip") == "Archives");
    assert(organizer.getCategoryForExtension(".rar") == "Archives");
    assert(organizer.getCategoryForExtension(".7z") == "Archives");
    
    // Проверяем, что неизвестные расширения попадают в категорию "Other"
    assert(organizer.getCategoryForExtension(".exe") == "Other");
    assert(organizer.getCategoryForExtension(".dll") == "Other");
    assert(organizer.getCategoryForExtension(".unknown") == "Other");
    
    // Проверяем регистронезависимость
    assert(organizer.getCategoryForExtension(".JPG") == "Images");
    assert(organizer.getCategoryForExtension(".PDF") == "Documents");
    
    std::cout << "Все тесты прошли успешно!" << std::endl;
}

int main() {
    testGetCategoryForExtension();
    return 0;
}