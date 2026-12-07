#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include <string.h>

static void show_error(const char *message) {
    MessageBoxA(NULL, message, "FadalOS Windows Launcher", MB_OK | MB_ICONERROR);
}

static void show_info(const char *message) {
    MessageBoxA(NULL, message, "FadalOS Windows Launcher", MB_OK | MB_ICONINFORMATION);
}

static int file_exists(const char *path) {
    DWORD attrs = GetFileAttributesA(path);
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static int join_path(char *out, size_t capacity, const char *dir, const char *name) {
    size_t len = strlen(dir);
    const char *slash = (len && (dir[len - 1] == '\\' || dir[len - 1] == '/')) ? "" : "\\";
    int written = snprintf(out, capacity, "%s%s%s", dir, slash, name);
    return written >= 0 && (size_t)written < capacity;
}

static int qemu_runtime_present(const char *qemu_path) {
    char directory[MAX_PATH];
    char dll[MAX_PATH];
    char *last_slash;
    strncpy(directory, qemu_path, sizeof(directory) - 1);
    directory[sizeof(directory) - 1] = '\0';
    last_slash = strrchr(directory, '\\');
    if (!last_slash) last_slash = strrchr(directory, '/');
    if (!last_slash) return 0;
    *last_slash = '\0';
    if (!join_path(dll, sizeof(dll), directory, "libcrypto-3-x64.dll") || !file_exists(dll)) return 0;
    if (!join_path(dll, sizeof(dll), directory, "libssl-3-x64.dll") || !file_exists(dll)) return 0;
    return 1;
}

static int accept_qemu(char *out, size_t capacity, const char *candidate) {
    if (!file_exists(candidate) || !qemu_runtime_present(candidate)) return 0;
    strncpy(out, candidate, capacity - 1);
    out[capacity - 1] = '\0';
    return 1;
}

static int find_qemu(char *out, size_t capacity, const char *bundle_dir, int bios) {
    char candidate[MAX_PATH];
    const char *executable = bios ? "qemu-system-i386.exe" : "qemu-system-x86_64.exe";
    const char *bios_known[] = {
        "C:\\Program Files\\qemu\\qemu-system-i386.exe",
        "C:\\Program Files\\QEMU\\qemu-system-i386.exe",
        "C:\\Program Files (x86)\\qemu\\qemu-system-i386.exe",
        "C:\\Program Files (x86)\\QEMU\\qemu-system-i386.exe"
    };
    const char *uefi_known[] = {
        "C:\\Program Files\\qemu\\qemu-system-x86_64.exe",
        "C:\\Program Files\\QEMU\\qemu-system-x86_64.exe",
        "C:\\Program Files (x86)\\qemu\\qemu-system-x86_64.exe",
        "C:\\Program Files (x86)\\QEMU\\qemu-system-x86_64.exe"
    };
    const char **known = bios ? bios_known : uefi_known;
    size_t known_count = sizeof(bios_known) / sizeof(bios_known[0]);
    if (join_path(candidate, sizeof(candidate), bundle_dir, executable) && accept_qemu(out, capacity, candidate)) return 1;
    if (SearchPathA(NULL, executable, NULL, sizeof(candidate), candidate, NULL) != 0 && accept_qemu(out, capacity, candidate)) return 1;
    {
        size_t i;
        for (i = 0; i < known_count; ++i) {
            if (accept_qemu(out, capacity, known[i])) return 1;
        }
    }
    return 0;
}

static int find_ovmf(char *out, size_t capacity, const char *bundle_dir, const char *qemu_path) {
    char qemu_dir[MAX_PATH];
    char *last_slash;
    const char *known[] = {
        "C:\\Program Files\\qemu\\share\\edk2-x86_64-code.fd",
        "C:\\Program Files\\QEMU\\share\\edk2-x86_64-code.fd",
        "C:\\Program Files (x86)\\qemu\\share\\edk2-x86_64-code.fd",
        "C:\\Program Files (x86)\\QEMU\\share\\edk2-x86_64-code.fd"
    };
    size_t i;
    if (join_path(out, capacity, bundle_dir, "OVMF_CODE.fd") && file_exists(out)) return 1;
    strncpy(qemu_dir, qemu_path, sizeof(qemu_dir) - 1);
    qemu_dir[sizeof(qemu_dir) - 1] = '\0';
    last_slash = strrchr(qemu_dir, '\\');
    if (!last_slash) last_slash = strrchr(qemu_dir, '/');
    if (last_slash) {
        *last_slash = '\0';
        if (join_path(out, capacity, qemu_dir, "share\\edk2-x86_64-code.fd") && file_exists(out)) return 1;
    }
    for (i = 0; i < sizeof(known) / sizeof(known[0]); ++i) {
        if (file_exists(known[i])) {
            strncpy(out, known[i], capacity - 1);
            out[capacity - 1] = '\0';
            return 1;
        }
    }
    return 0;
}

static int quote_arg(char *out, size_t capacity, const char *value) {
    int written = snprintf(out, capacity, "\"%s\"", value);
    return written >= 0 && (size_t)written < capacity;
}

static void open_qemu_setup(const char *bundle_dir) {
    char setup[MAX_PATH];
    if (join_path(setup, sizeof(setup), bundle_dir, "FadalWatch-Install-QEMU.cmd") && file_exists(setup)) {
        ShellExecuteA(NULL, "open", setup, NULL, bundle_dir, SW_SHOWNORMAL);
    }
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show) {
    char module[MAX_PATH];
    char bundle_dir[MAX_PATH];
    char image[MAX_PATH];
    char qemu[MAX_PATH];
    char ovmf[MAX_PATH];
    char quoted_qemu[MAX_PATH + 4];
    char quoted_image[MAX_PATH + 4];
    char quoted_ovmf[MAX_PATH + 4];
    char command[4096];
    char *last_slash;
    STARTUPINFOA startup;
    PROCESS_INFORMATION process;
    (void)instance;
    (void)previous;
    (void)show;

    int bios = command_line != NULL && strstr(command_line, "--bios") != NULL;

    if (!GetModuleFileNameA(NULL, module, sizeof(module))) {
        show_error("FadalOS launcher could not locate itself.");
        return 1;
    }
    strncpy(bundle_dir, module, sizeof(bundle_dir) - 1);
    bundle_dir[sizeof(bundle_dir) - 1] = '\0';
    last_slash = strrchr(bundle_dir, '\\');
    if (!last_slash) last_slash = strrchr(bundle_dir, '/');
    if (!last_slash) {
        show_error("FadalOS launcher has an invalid installation directory.");
        return 1;
    }
    *last_slash = '\0';

    if (!join_path(image, sizeof(image), bundle_dir, bios ? "fadal-kernel.img" : "fadal-uefi.img") || !file_exists(image)) {
        show_error(bios ?
            "FadalOS BIOS image is missing. Keep fadal-kernel.img beside FadalWatch.exe." :
            "FadalOS graphical image is missing. Keep fadal-uefi.img beside FadalWatch.exe.");
        return 1;
    }
    if (!find_qemu(qemu, sizeof(qemu), bundle_dir, bios)) {
        open_qemu_setup(bundle_dir);
        show_info("QEMU is not installed yet. The FadalOS setup window is downloading and installing it now.\n\nWait for the installer and Windows UAC prompt to finish, then run FadalWatch.exe again.");
        return 1;
    }
    if (!bios && !find_ovmf(ovmf, sizeof(ovmf), bundle_dir, qemu)) {
        show_error("FadalOS graphical boot needs OVMF_CODE.fd. Keep it beside FadalWatch.exe or install the complete QEMU package.");
        return 1;
    }
    if (!quote_arg(quoted_qemu, sizeof(quoted_qemu), qemu) ||
        !quote_arg(quoted_image, sizeof(quoted_image), image) ||
        (!bios && !quote_arg(quoted_ovmf, sizeof(quoted_ovmf), ovmf))) {
        show_error("FadalOS launcher path is too long for the Windows command line.");
        return 1;
    }

    if (bios) {
        snprintf(command, sizeof(command),
            "%s -accel tcg -machine pc -m 64M -boot c -drive format=raw,file=%s "
            "-netdev user,id=fadalnet,hostname=fadalos-windows "
            "-device rtl8139,netdev=fadalnet -display default -no-reboot -no-shutdown",
            quoted_qemu, quoted_image);
    } else {
        snprintf(command, sizeof(command),
            "%s -accel tcg -machine q35 -m 128M -bios %s -boot order=c "
            "-drive format=raw,if=ide,file=%s "
            "-netdev user,id=fadalnet,hostname=fadalos-windows "
            "-device rtl8139,netdev=fadalnet -display default -no-reboot -no-shutdown",
            quoted_qemu, quoted_ovmf, quoted_image);
    }
    memset(&startup, 0, sizeof(startup));
    startup.cb = sizeof(startup);
    memset(&process, 0, sizeof(process));
    if (!CreateProcessA(NULL, command, NULL, NULL, FALSE, 0, NULL, bundle_dir, &startup, &process)) {
        char message[512];
        snprintf(message, sizeof(message), "Could not start QEMU (Windows error %lu).", (unsigned long)GetLastError());
        show_error(message);
        return 1;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return 0;
}
