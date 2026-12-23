#define _GNU_SOURCE
#include <errno.h>
#include <foundation/runtime.h>
#include <pwd.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

static void copy_result(fdn_string *result, const char *value)
{
    fdn_string source = fdn_string_static(value, strlen(value));
    *result = foundation_runtime_string_copy(&source);
}

static char *native_text(const fdn_string *value)
{
    return strndup(value->data ? value->data : "", value->length);
}

int32_t monitor_signal(int32_t pid, int32_t signal)
{
    return kill((pid_t) pid, signal) == 0 ? 0 : errno;
}

void monitor_error_text(int32_t code, fdn_string *result)
{
    char buffer[256] = "";
    copy_result(result, strerror_r(code, buffer, sizeof buffer));
}

int32_t monitor_process(void)
{
    return (int32_t) getpid();
}

int64_t monitor_user(void)
{
    return (int64_t) getuid();
}

int64_t monitor_page_size(void)
{
    long size = sysconf(_SC_PAGESIZE);
    return size > 0 ? size : 4096;
}

int32_t monitor_processors(void)
{
    long count = sysconf(_SC_NPROCESSORS_ONLN);
    return count > 0 ? (int32_t) count : 1;
}

int32_t monitor_user_name(int64_t user, fdn_string *result)
{
    struct passwd entry;
    struct passwd *found = NULL;
    char buffer[4096];
    if (getpwuid_r((uid_t) user, &entry, buffer, sizeof buffer, &found) != 0 || !found)
        return 0;
    copy_result(result, found->pw_name);
    return 1;
}

int64_t monitor_path_owner(const fdn_string *path)
{
    struct stat info;
    char *name = native_text(path);
    int64_t owner = name && stat(name, &info) == 0 ? (int64_t) info.st_uid : -1;
    free(name);
    return owner;
}

int64_t monitor_allocated_size(const fdn_string *path)
{
    struct stat info;
    char *name = native_text(path);
    int64_t size = name && stat(name, &info) == 0 ? (int64_t) info.st_blocks * 512 : -1;
    free(name);
    return size;
}
