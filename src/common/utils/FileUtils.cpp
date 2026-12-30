#include <compiler/common/utils/FileUtils.h>

#include <cerrno>
#include <cstdio>
#include <format>
#include <random>

namespace cpp20::compiler::utils {

namespace fs = std::filesystem;

namespace {

std::error_code lastError() { return {errno, std::generic_category()}; }

std::FILE* open(const fs::path& path, bool exclusive) {
#ifdef _WIN32
    std::FILE* file = nullptr;
    return _wfopen_s(&file, path.c_str(), exclusive ? L"wbx" : L"wb") == 0 ? file : nullptr;
#else
    return std::fopen(path.c_str(), exclusive ? "wbx" : "wb");
#endif
}

// Closes the file too: the system can keep an error until then.
std::error_code writeAndClose(std::FILE* file, std::span<const std::uint8_t> bytes) {
    std::error_code error;
    if (std::fwrite(bytes.data(), 1, bytes.size(), file) != bytes.size()) {
        error = lastError();
    }
    if (std::fclose(file) != 0 && !error) {
        error = lastError();
    }
    return error;
}

}  // namespace

std::string describe(const std::error_code& error) {
    if (error == std::errc::no_such_file_or_directory || error == std::errc::not_a_directory) {
        return "no existe";
    }
    if (error == std::errc::permission_denied) {
        return "no hay permiso";
    }
    if (error == std::errc::no_space_on_device) {
        return "no queda sitio en el disco";
    }
    if (error == std::errc::too_many_symbolic_link_levels) {
        return "hay un bucle de enlaces simbólicos";
    }
    return "el sistema dice: " + error.message();
}

std::string writeFile(const fs::path& path, std::span<const std::uint8_t> bytes) {
    std::error_code error;
    const fs::file_status status = fs::status(path, error);
    if (fs::is_directory(status)) {
        return "es una carpeta";
    }
    // A device such as /dev/null has to stay where it is.
    if (fs::exists(status) && !fs::is_regular_file(status)) {
        std::FILE* device = open(path, false);
        error = device == nullptr ? lastError() : writeAndClose(device, bytes);
        return error ? describe(error) : "";
    }

    // In the same folder, because a file only changes its name at once inside a disk.
    std::random_device random;
    fs::path temporary;
    std::FILE* file = nullptr;
    do {
        temporary = path.parent_path() / std::format("cpp20-compiler-{:08x}.tmp", random());
        file = open(temporary, true);
    } while (file == nullptr && lastError() == std::errc::file_exists);
    if (file == nullptr) {
        error = lastError();
        return error == std::errc::no_such_file_or_directory ? "no existe la carpeta"
                                                             : describe(error);
    }

    error = writeAndClose(file, bytes);
    if (!error) {
        fs::rename(temporary, path, error);
    }
    if (error) {
        std::error_code ignored;
        fs::remove(temporary, ignored);
        return describe(error);
    }
    return "";
}

}  // namespace cpp20::compiler::utils
