#include "Organizer.h"
#include <iostream>
#include <filesystem>
#include <cassert>
#include <cctype>

Organizer::Organizer(bool dry_run) : dry_run_(dry_run) {
    initialize_extension_mapping();
}

void Organizer::setLogCallback(LogCallback cb) {
    log_callback_ = std::move(cb);
}

void Organizer::log(const std::string& message) const {
    if (log_callback_) {
        log_callback_(message);
    } else {
        std::cout << message << std::endl;
    }
}

void Organizer::logError(const std::string& message) const {
    if (log_callback_) {
        log_callback_(message);
    } else {
        std::cerr << message << std::endl;
    }
}

void Organizer::initialize_extension_mapping() {
    // Карты расширений для каждой категории
    extension_mapping_[".jpg"] = "Images";
    extension_mapping_[".jpeg"] = "Images";
    extension_mapping_[".png"] = "Images";
    extension_mapping_[".gif"] = "Images";
    extension_mapping_[".bmp"] = "Images";
    extension_mapping_[".webp"] = "Images";
    extension_mapping_[".svg"] = "Images";
    extension_mapping_[".heic"] = "Images";
    
    extension_mapping_[".pdf"] = "Documents";
    extension_mapping_[".docx"] = "Documents";
    extension_mapping_[".txt"] = "Documents";
    extension_mapping_[".rtf"] = "Documents";
    extension_mapping_[".odt"] = "Documents";
    extension_mapping_[".xlsx"] = "Documents";
    extension_mapping_[".xls"] = "Documents";
    extension_mapping_[".csv"] = "Documents";
    extension_mapping_[".pptx"] = "Documents";
    extension_mapping_[".md"] = "Documents";
    
    extension_mapping_[".zip"] = "Archives";
    extension_mapping_[".rar"] = "Archives";
    extension_mapping_[".7z"] = "Archives";
    extension_mapping_[".tar"] = "Archives";
    extension_mapping_[".gz"] = "Archives";

    extension_mapping_[".mp3"] = "Audio";
    extension_mapping_[".wav"] = "Audio";
    extension_mapping_[".flac"] = "Audio";
    extension_mapping_[".ogg"] = "Audio";
    extension_mapping_[".aac"] = "Audio";

    extension_mapping_[".mp4"] = "Video";
    extension_mapping_[".mkv"] = "Video";
    extension_mapping_[".avi"] = "Video";
    extension_mapping_[".mov"] = "Video";
    extension_mapping_[".webm"] = "Video";
}

std::string Organizer::get_category_by_extension(const std::string& extension) const {
    auto it = extension_mapping_.find(extension);
    if (it != extension_mapping_.end()) {
        return it->second;
    }
    return "Other";
}

std::string Organizer::getCategoryForExtension(const std::string& extension) const {
    std::string lower_ext = extension;
    for (char& c : lower_ext) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return get_category_by_extension(lower_ext);
}

void Organizer::process_file(const std::filesystem::path& file_path) {
    // Имя файла (безопасно: u8string может быть пустым)
    const std::string filename = file_path.filename().string();
    if (filename.empty()) {
        return;
    }
    // UTF-8 представление имени для корректного вывода в консоль (CP_UTF8)
    const std::string filename_u8 =
        reinterpret_cast<const char*>(file_path.filename().u8string().c_str());

    // Пропускаем директории и скрытые файлы
    if (std::filesystem::is_directory(file_path)) {
        return;
    }

    if (filename.front() == '.') {
        return;
    }
    
    std::string extension = file_path.extension().string();
    // Преобразуем расширение в нижний регистр для сравнения
    for (char& c : extension) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    
    std::string category = get_category_by_extension(extension);
    
    if (category == "Other") {
        return; // Не перемещаем файлы без категории
    }
    
    std::filesystem::path destination_dir = file_path.parent_path() / category;
    std::filesystem::path destination = destination_dir / file_path.filename();
    if (std::filesystem::exists(destination)) {
        logError("Файл уже существует в целевой папке: " + destination.string());
        return;
    }
    if (!dry_run_) {
        try {
            std::filesystem::create_directories(destination_dir);
            std::filesystem::rename(file_path, destination);
            log("Перемещен: " + filename_u8 + " -> " + category + "/" + filename_u8);
        } catch (const std::filesystem::filesystem_error& ex) {
            logError("Ошибка при перемещении файла " + filename_u8 + ": " + ex.what());
        }
    } else {
        log("[ПЛАН] Переместить: " + filename_u8 + " -> " + category + "/" + filename_u8);
    }
}

void Organizer::organize(const std::filesystem::path& folder_path) {
    if (!std::filesystem::exists(folder_path)) {
        logError("Папка не существует: " + folder_path.string());
        return;
    }
    
    if (!std::filesystem::is_directory(folder_path)) {
        logError("Указанный путь не является папкой: " + folder_path.string());
        return;
    }
    
    // Сначала собираем список файлов, чтобы не изменять каталог
    // во время итерации (иначе инвалидация итератора — UB).
    std::vector<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(folder_path)) {
        files.push_back(entry.path());
    }

    // Затем перемещаем по собранному списку.
    for (const auto& file_path : files) {
        process_file(file_path);
    }
}