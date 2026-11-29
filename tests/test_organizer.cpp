#include <cassert>
#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include "../include/Organizer.h"

namespace fs = std::filesystem;

void testGetCategoryForExtension() {
    Organizer organizer;

    assert(organizer.getCategoryForExtension(".jpg") == "Images");
    assert(organizer.getCategoryForExtension(".jpeg") == "Images");
    assert(organizer.getCategoryForExtension(".png") == "Images");
    assert(organizer.getCategoryForExtension(".webp") == "Images");
    assert(organizer.getCategoryForExtension(".bmp") == "Images");
    assert(organizer.getCategoryForExtension(".svg") == "Images");
    assert(organizer.getCategoryForExtension(".heic") == "Images");
    assert(organizer.getCategoryForExtension(".pdf") == "Documents");
    assert(organizer.getCategoryForExtension(".docx") == "Documents");
    assert(organizer.getCategoryForExtension(".txt") == "Documents");
    assert(organizer.getCategoryForExtension(".xlsx") == "Documents");
    assert(organizer.getCategoryForExtension(".xls") == "Documents");
    assert(organizer.getCategoryForExtension(".csv") == "Documents");
    assert(organizer.getCategoryForExtension(".pptx") == "Documents");
    assert(organizer.getCategoryForExtension(".rtf") == "Documents");
    assert(organizer.getCategoryForExtension(".md") == "Documents");
    assert(organizer.getCategoryForExtension(".zip") == "Archives");
    assert(organizer.getCategoryForExtension(".rar") == "Archives");
    assert(organizer.getCategoryForExtension(".7z") == "Archives");
    assert(organizer.getCategoryForExtension(".mp3") == "Audio");
    assert(organizer.getCategoryForExtension(".wav") == "Audio");
    assert(organizer.getCategoryForExtension(".flac") == "Audio");
    assert(organizer.getCategoryForExtension(".ogg") == "Audio");
    assert(organizer.getCategoryForExtension(".aac") == "Audio");
    assert(organizer.getCategoryForExtension(".mp4") == "Video");
    assert(organizer.getCategoryForExtension(".mkv") == "Video");
    assert(organizer.getCategoryForExtension(".avi") == "Video");
    assert(organizer.getCategoryForExtension(".mov") == "Video");
    assert(organizer.getCategoryForExtension(".webm") == "Video");

    assert(organizer.getCategoryForExtension(".exe") == "Other");
    assert(organizer.getCategoryForExtension(".dll") == "Other");
    assert(organizer.getCategoryForExtension(".unknown") == "Other");

    assert(organizer.getCategoryForExtension("") == "Other");
    assert(organizer.getCategoryForExtension("Makefile") == "Other");

    assert(organizer.getCategoryForExtension(".JPG") == "Images");
    assert(organizer.getCategoryForExtension(".PDF") == "Documents");

    std::cout << "testGetCategoryForExtension: OK" << std::endl;
}

static fs::path makeTempDir() {
    fs::path p = fs::temp_directory_path() / "organizer_test";
    fs::remove_all(p);
    fs::create_directories(p);
    return p;
}

void testDryRun() {
    fs::path dir = makeTempDir();
    {
        std::ofstream(dir / "a.pdf", std::ios::binary) << "x";
    }
    Organizer organizer(true);
    organizer.organize(dir);
    assert(fs::exists(dir / "a.pdf"));
    assert(!fs::exists(dir / "Documents" / "a.pdf"));
    fs::remove_all(dir);
    std::cout << "testDryRun: OK" << std::endl;
}

void testRealMove() {
    fs::path dir = makeTempDir();
    {
        std::ofstream(dir / "b.jpg", std::ios::binary) << "x";
    }
    Organizer organizer(false);
    organizer.organize(dir);
    assert(!fs::exists(dir / "b.jpg"));
    assert(fs::exists(dir / "Images" / "b.jpg"));
    fs::remove_all(dir);
    std::cout << "testRealMove: OK" << std::endl;
}

void testAudioVideoMove() {
    fs::path dir = makeTempDir();
    {
        std::ofstream(dir / "song.mp3", std::ios::binary) << "x";
        std::ofstream(dir / "clip.mp4", std::ios::binary) << "x";
    }
    Organizer organizer(false);
    organizer.organize(dir);
    assert(!fs::exists(dir / "song.mp3"));
    assert(fs::exists(dir / "Audio" / "song.mp3"));
    assert(!fs::exists(dir / "clip.mp4"));
    assert(fs::exists(dir / "Video" / "clip.mp4"));
    fs::remove_all(dir);
    std::cout << "testAudioVideoMove: OK" << std::endl;
}

void testHiddenIgnored() {
    fs::path dir = makeTempDir();
    {
        std::ofstream(dir / ".hidden.pdf", std::ios::binary) << "x";
    }
    Organizer organizer(false);
    organizer.organize(dir);
    assert(fs::exists(dir / ".hidden.pdf"));
    assert(!fs::exists(dir / "Documents" / ".hidden.pdf"));
    fs::remove_all(dir);
    std::cout << "testHiddenIgnored: OK" << std::endl;
}

void testNestedIgnored() {
    fs::path dir = makeTempDir();
    fs::create_directories(dir / "sub");
    {
        std::ofstream(dir / "sub" / "c.pdf", std::ios::binary) << "x";
    }
    Organizer organizer(false);
    organizer.organize(dir);
    assert(fs::exists(dir / "sub" / "c.pdf"));
    assert(!fs::exists(dir / "Documents" / "c.pdf"));
    fs::remove_all(dir);
    std::cout << "testNestedIgnored: OK" << std::endl;
}

void testConflict() {
    fs::path dir = makeTempDir();
    fs::create_directories(dir / "Documents");
    {
        std::ofstream(dir / "Documents" / "d.pdf", std::ios::binary) << "existing";
        std::ofstream(dir / "d.pdf", std::ios::binary) << "new";
    }
    Organizer organizer(false);
    organizer.organize(dir);
    assert(fs::exists(dir / "d.pdf"));
    assert(fs::exists(dir / "Documents" / "d.pdf"));
    fs::remove_all(dir);
    std::cout << "testConflict: OK" << std::endl;
}

void testRussianAndSpaces() {
    fs::path dir = makeTempDir();
    {
        std::ofstream(dir / u8"Отчет 2026.PDF", std::ios::binary) << "x";
    }
    Organizer organizer(false);
    organizer.organize(dir);
    assert(!fs::exists(dir / u8"Отчет 2026.PDF"));
    assert(fs::exists(dir / "Documents" / u8"Отчет 2026.PDF"));
    fs::remove_all(dir);
    std::cout << "testRussianAndSpaces: OK" << std::endl;
}

int main() {
    testGetCategoryForExtension();
    testDryRun();
    testRealMove();
    testAudioVideoMove();
    testHiddenIgnored();
    testNestedIgnored();
    testConflict();
    testRussianAndSpaces();
    std::cout << "Все тесты прошли успешно!" << std::endl;
    return 0;
}
