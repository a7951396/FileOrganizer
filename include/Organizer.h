#ifndef ORGANIZER_H
#define ORGANIZER_H

#include <filesystem>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

class Organizer {
public:
    explicit Organizer(bool dry_run = false);

    // Колбэк для сообщений (лог в окне / консоли). Если не задан — вывод в cout/cerr.
    using LogCallback = std::function<void(const std::string&)>;
    void setLogCallback(LogCallback cb);

    void organize(const std::filesystem::path& folder_path);
    std::string getCategoryForExtension(const std::string& extension) const;
    
private:
    bool dry_run_;
    std::unordered_map<std::string, std::string> extension_mapping_;
    LogCallback log_callback_;
    
    void initialize_extension_mapping();
    std::string get_category_by_extension(const std::string& extension) const;
    void process_file(const std::filesystem::path& file_path);

    // Внутренние помощники вывода: callback, иначе cout/cerr.
    void log(const std::string& message) const;
    void logError(const std::string& message) const;
};

#endif // ORGANIZER_H