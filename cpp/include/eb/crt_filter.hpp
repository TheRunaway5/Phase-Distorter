#pragma once
#include <filesystem>
#include <memory>
namespace eb {
// GPU-only postprocessing, before UI. Custom fragments use the same texture,
// coordinates and uniforms as the built-in CRT. A GL context must outlive this owner.
class CrtFilter {
public:
    CrtFilter();
    explicit CrtFilter(const std::filesystem::path& fragment_file);
    ~CrtFilter();
    CrtFilter(const CrtFilter&) = delete;
    CrtFilter& operator=(const CrtFilter&) = delete;
    void draw(unsigned native_texture, int source_width, int source_height, bool direct_scene);
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}
