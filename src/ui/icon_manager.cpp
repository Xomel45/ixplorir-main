#include "icon_manager.hpp"
#include <stb_image.h>
#include <print>

namespace ui {

void IconManager::load_all(const std::filesystem::path& icons_dir)
{
    if (!std::filesystem::exists(icons_dir)) {
        std::println(stderr, "[!] Icons directory not found: {}", icons_dir.string());
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(icons_dir)) {
        if (!entry.is_regular_file()) continue;
        if (entry.path().extension() != ".png") continue;

        std::string name = entry.path().stem().string();
        IconTexture tex  = upload_png(entry.path());

        if (tex.id)
            m_icons[name] = tex;
        else
            std::println(stderr, "[!] Failed to load icon: {}", name);
    }

    std::println("[+] Loaded {} icon(s).", m_icons.size());
}

ImTextureID IconManager::get(const std::string& name) const
{
    auto it = m_icons.find(name);
    return it != m_icons.end() ? it->second.id : nullptr;
}

void IconManager::draw(const std::string& name, IconSize size) const
{
    ImTextureID id = get(name);
    float       s  = static_cast<float>(size);

    if (id != 0)
        ImGui::Image(id, ImVec2(s, s));
    else
        ImGui::Dummy(ImVec2(s, s)); // заглушка если иконка не найдена
}

IconManager::IconTexture IconManager::upload_png(const std::filesystem::path& path)
{
    int w, h, ch;
    uint8_t* pixels = stbi_load(path.string().c_str(), &w, &h, &ch, 4);
    if (!pixels) return {};

    /* TODO:
     *  1. Создать VkImage 256x256 RGBA
     *  2. Загрузить pixels через staging buffer
     *  3. Создать VkImageView + VkSampler (VK_FILTER_LINEAR)
     *  4. Зарегистрировать в ImGui через ImGui_ImplVulkan_AddTexture()
     *  5. Вернуть полученный ImTextureID
     */

    stbi_image_free(pixels);
    return {}; // заменить на реальный ImTextureID после реализации Vulkan
}

std::string IconManager::name_for_extension(const std::string& ext)
{
    if (ext == ".c")                                    return "file_c";
    if (ext == ".cpp" || ext == ".cc" || ext == ".cxx") return "file_cpp";
    if (ext == ".h")                                    return "file_h";
    if (ext == ".hpp" || ext == ".hxx")                 return "file_hpp";
    if (ext == ".py")                                   return "file_py";
    if (ext == ".sh" || ext == ".bash")                 return "file_sh";
    if (ext == ".ps1")                                  return "file_ps";
    if (ext == ".txt" || ext == ".md" || ext == ".log") return "file_txt";
    if (ext == ".exe" || ext == ".out" || ext == ".bin") return "file_executable";

    if (ext == ".png"  || ext == ".jpg" || ext == ".jpeg" ||
        ext == ".gif"  || ext == ".bmp" || ext == ".webp" ||
        ext == ".svg"  || ext == ".ico")                return "image";

    if (ext == ".mp3"  || ext == ".wav" || ext == ".flac" ||
        ext == ".ogg"  || ext == ".aac" || ext == ".m4a") return "music";

    if (ext == ".mp4"  || ext == ".avi" || ext == ".mkv" ||
        ext == ".mov"  || ext == ".webm"|| ext == ".flv") return "video";

    if (ext == ".zip"  || ext == ".tar" || ext == ".gz"  ||
        ext == ".7z"   || ext == ".rar" || ext == ".bz2" ||
        ext == ".xz"   || ext == ".zst")                return "archive";

    return "file";
}

std::string IconManager::name_for_file(const std::filesystem::path& path, bool restricted)
{
    std::string base = name_for_extension(path.extension().string());

    if (!restricted) return base;

    /* иконки folder/image/music/video используют "-ra", файловые — "_ra" */
    if (base == "image" || base == "music" || base == "video")
        return base + "-ra";

    return base + "_ra";
}

std::string IconManager::name_for_folder(bool restricted)
{
    return restricted ? "folder-ra" : "folder";
}

void IconManager::destroy()
{
    /* TODO: освободить VkImage / VkDeviceMemory для каждой иконки */
    m_icons.clear();
}

} // namespace ui
