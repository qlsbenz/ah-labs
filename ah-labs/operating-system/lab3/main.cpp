#include <dirent.h>
#include <sys/stat.h>

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static bool access_error(int error) {
    return error == EACCES || error == EPERM;
}

static bool report_error(const char* operation, const char* path, int error) {
    std::fprintf(stderr, "%s «%s»: %s\n", operation, path, std::strerror(error));
    return false;
}

static bool check_entry(const char* path, const struct stat& target, size_t& count) {
    struct stat entry;
    if (lstat(path, &entry) != 0) {
        const int error = errno;
        return error == ENOENT || access_error(error) ||
               report_error("Не удалось проверить запись", path, error);
    }
    if (!S_ISLNK(entry.st_mode)) {
        return true;
    }

    struct stat destination;
    if (stat(path, &destination) != 0) {
        const int error = errno;
        return error == ENOENT || error == ENOTDIR || error == ELOOP ||
               access_error(error) || report_error("Не удалось разрешить ссылку", path, error);
    }
    if (destination.st_dev == target.st_dev && destination.st_ino == target.st_ino) {
        std::puts(path);
        ++count;
    }
    return true;
}

static bool scan_directory(const char* path, const struct stat& target, size_t& count) {
    DIR* directory = opendir(path);
    if (directory == NULL) {
        const int error = errno;
        return access_error(error) || report_error("Не удалось открыть каталог", path, error);
    }

    const char* separator = std::strcmp(path, "/") == 0 ? "" : "/";
    bool success = true;
    while (success) {
        errno = 0;
        const struct dirent* entry = readdir(directory);
        if (entry == NULL) {
            const int error = errno;
            if (error != 0 && error != ENOENT && !access_error(error)) {
                success = report_error("Не удалось прочитать каталог", path, error);
            }
            break;
        }

        const size_t length = std::strlen(path) + std::strlen(separator) +
                              std::strlen(entry->d_name) + 1;
        char* entry_path = static_cast<char*>(std::malloc(length));
        if (entry_path == NULL) {
            success = report_error("Не удалось выделить память", path, errno);
            break;
        }
        std::snprintf(entry_path, length, "%s%s%s", path, separator, entry->d_name);
        success = check_entry(entry_path, target, count);
        std::free(entry_path);
    }

    if (closedir(directory) != 0 && success) {
        return report_error("Не удалось закрыть каталог", path, errno);
    }
    return success;
}

int main() {
    char* path = realpath(".", NULL);
    if (path == NULL) {
        report_error("Не удалось определить текущий каталог", ".", errno);
        return EXIT_FAILURE;
    }

    struct stat target;
    if (stat(path, &target) != 0) {
        report_error("Не удалось проверить текущий каталог", path, errno);
        std::free(path);
        return EXIT_FAILURE;
    }

    size_t count = 0;
    while (true) {
        if (!scan_directory(path, target, count)) {
            std::free(path);
            return EXIT_FAILURE;
        }
        if (std::strcmp(path, "/") == 0) {
            break;
        }
        char* separator = std::strrchr(path, '/');
        if (separator == path) {
            ++separator;
        }
        *separator = '\0';
    }

    std::free(path);
    std::printf("Всего символических ссылок: %zu\n", count);
    return EXIT_SUCCESS;
}
