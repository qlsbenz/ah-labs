#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

[[noreturn]] static void fail(const std::string& what,
                              const std::string& path) {
  std::fprintf(stderr, "Error: %s '%s': %s\n", what.c_str(), path.c_str(),
               std::strerror(errno));
  std::exit(EXIT_FAILURE);
}

static std::string current_dir() {
  char buf[PATH_MAX];
  if (getcwd(buf, sizeof(buf)) == nullptr)
    fail("failed to get the working directoryг", ".");
  return std::string(buf);
}

static std::string parent_of(const std::string& path) {
  std::size_t pos = path.rfind('/');
  if (pos == std::string::npos || pos == 0) return "/";
  return path.substr(0, pos);
}

static int scan_directory(const std::string& dir, const struct stat& target) {
  DIR* d = opendir(dir.c_str());
  if (d == nullptr) fail("failed to open directory", dir);

  int count = 0;
  errno = 0;
  while (dirent* entry = readdir(d)) {
    std::string full = (dir == "/" ? "" : dir) + "/" + entry->d_name;

    struct stat link_info;
    if (lstat(full.c_str(), &link_info) != 0) {
      int saved = errno;
      closedir(d);
      errno = saved;
      fail("lstat failed for", full);
    }
    if (!S_ISLNK(link_info.st_mode)) {
      errno = 0;
      continue;
    }

    struct stat dest_info;
    if (stat(full.c_str(), &dest_info) != 0) {
      if (errno == ENOENT || errno == ENOTDIR || errno == ELOOP) {
        errno = 0;
        continue;
      }
      int saved = errno;
      closedir(d);
      errno = saved;
      fail("stat failed for", full);
    }

    if (dest_info.st_dev == target.st_dev &&
        dest_info.st_ino == target.st_ino) {
      std::printf("%s\n", full.c_str());
      ++count;
    }
    errno = 0;
  }

  if (errno != 0) {
    int saved = errno;
    closedir(d);
    errno = saved;
    fail("directory reading error", dir);
  }

  if (closedir(d) != 0) fail("failed to close directory", dir);
  return count;
}

int main() {
  std::string dir = current_dir();

  struct stat target;
  if (stat(dir.c_str(), &target) != 0)
    fail("stat failed for the source directory", dir);

  std::printf("Source directory: %s\n", dir.c_str());
  std::printf("Found soft links:\n");

  int total = 0;
  while (true) {
    total += scan_directory(dir, target);
    if (dir == "/") break;
    dir = parent_of(dir);
  }

  std::printf("Total linksк: %d\n", total);
  return EXIT_SUCCESS;
}