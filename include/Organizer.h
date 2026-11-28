#ifndef ORGANIZER_H
#define ORGANIZER_H

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

class Organizer {
public:
    explicit Organizer(bool dry_run = false);
    
    void organize(const std::filesystem::path& folder_path);
    std::string getCategoryForExtension(const std::string& extension) const;
    
private:
    bool dry_run_;
    std::unordered_map<std::string, std::string> extension_mapping_;
    
    void initialize_extension_mapping();
    std::string get_category_by_extension(const std::string& extension) const;
    void process_file(const std::filesystem::path& file_path);
};

#endif // ORGANIZER_H