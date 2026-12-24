// Linux cannot make a Windows installer. `oxy build` never asks for it there, but Blood needs the names.
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

int32_t oxy_cli_enter_side(void) { return chdir("src-oxy"); }

int32_t oxy_cli_finish_program(const uint8_t *path, size_t path_len, const uint8_t *icon, size_t icon_len, const uint8_t *title, size_t title_len, const uint8_t *publisher, size_t publisher_len, const uint8_t *version, size_t version_len) {
    (void)path, (void)path_len, (void)icon, (void)icon_len, (void)title, (void)title_len, (void)publisher, (void)publisher_len, (void)version, (void)version_len;
    return -1;
}

int32_t oxy_cli_make_msi(const uint8_t *path, size_t path_len, const uint8_t *steps, size_t steps_len, int32_t *failed) {
    (void)path, (void)path_len, (void)steps, (void)steps_len;
    *failed = 0;
    return -1;
}

int32_t oxy_cli_add_files(const uint8_t *path, size_t path_len, const uint8_t *files, size_t files_len) { return (void)path, (void)path_len, (void)files, (void)files_len, -1; }
int32_t oxy_cli_own_path(uint8_t *out, size_t room) { return (void)out, (void)room, 0; }
