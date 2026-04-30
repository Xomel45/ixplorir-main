#pragma once

#include <imgui.h>
#include <string>
#include <unordered_map>
#include <filesystem>

namespace ui {

enum class IconSize : int {
    Px16  = 16,
    Px32  = 32,
    Px64  = 64,
    Px96  = 96,
    Px128 = 128,
    Px256 = 256,
};

class IconManager {
public:
    /* Загружает все PNG из указанной директории */
    void load_all(const std::filesystem::path& icons_dir);

    /* Возвращает ImTextureID по имени иконки (без расширения) */
    ImTextureID get(const std::string& name) const;

    /* Хелпер: рендерит иконку нужного размера */
    void draw(const std::string& name, IconSize size) const;

    /* Возвращает имя иконки по расширению файла */
    static std::string name_for_extension(const std::string& ext);

    /* Возвращает имя иконки с учётом ограниченного доступа */
    static std::string name_for_file(const std::filesystem::path& path, bool restricted);
    static std::string name_for_folder(bool restricted);

    void destroy();

    ~IconManager() { destroy(); }

private:
    struct IconTexture {
        ImTextureID id     = 0;
        /* TODO: хранить VkImage / VkDeviceMemory для cleanup */
    };

    std::unordered_map<std::string, IconTexture> m_icons;

    /* TODO: принимать VkDevice / VkQueue при init для загрузки текстур */
    IconTexture upload_png(const std::filesystem::path& path);
};

} // namespace ui
