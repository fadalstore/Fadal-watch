#include <efi.h>
#include <efilib.h>
#include "net.h"
#include "page_tables.h"

#define FADAL_UEFI_MAGIC 0x46444c3634ULL /* "FDL64" */
#define FADAL_UEFI_VERSION_LEGACY 2U
#define FADAL_UEFI_VERSION_CURRENT 3U
#define FADAL_UEFI_MAX_IMAGE (64U * 1024U * 1024U)
#define FADAL_LAYOUT_MAGIC 0x314d5046U /* "FPM1" */
#define FADAL_LAYOUT_VERSION 1U
#define FADAL_PAGE_SIZE 4096U

typedef struct {
    UINT64 magic;
    UINT32 version;
    UINT32 header_size;
    UINT64 memory_size;
    UINT64 entry_offset;
} FADAL_UEFI_HEADER;

typedef struct {
    UINT32 magic;
    UINT32 version;
    UINT32 text_start;
    UINT32 text_end;
    UINT32 rodata_start;
    UINT32 rodata_end;
    UINT32 data_start;
    UINT32 data_end;
    UINT32 bss_start;
    UINT32 memory_end;
} FADAL_MEMORY_LAYOUT;

typedef struct {
    UINT64 base;
    UINT32 width;
    UINT32 height;
    UINT32 pixels_per_scanline;
    UINT32 pixel_format;
} FADAL_FRAMEBUFFER;

typedef struct _EFI_HTTP_PROTOCOL EFI_HTTP_PROTOCOL;
typedef struct { UINT32 Method; CHAR16 *Url; } FADAL_HTTP_REQUEST_DATA;
typedef struct { UINT32 StatusCode; } FADAL_HTTP_RESPONSE_DATA;
typedef struct { CHAR8 *FieldName; CHAR8 *FieldValue; } FADAL_HTTP_HEADER;
typedef struct {
    union { FADAL_HTTP_REQUEST_DATA *Request; FADAL_HTTP_RESPONSE_DATA *Response; } Data;
    UINTN HeaderCount;
    FADAL_HTTP_HEADER *Headers;
    UINTN BodyLength;
    VOID *Body;
} FADAL_HTTP_MESSAGE;
typedef struct { EFI_EVENT Event; EFI_STATUS Status; FADAL_HTTP_MESSAGE *Message; } FADAL_HTTP_TOKEN;
typedef struct { UINT32 HttpVersion; UINT32 TimeOutMillisec; BOOLEAN LocalAddressIsIPv6; VOID *AccessPoint; } FADAL_HTTP_CONFIG_DATA;
typedef struct { BOOLEAN UseDefaultAddress; UINT8 LocalAddress[4]; UINT8 LocalSubnet[4]; UINT16 LocalPort; } FADAL_HTTPV4_ACCESS_POINT;
typedef EFI_STATUS (EFIAPI *FADAL_HTTP_CONFIGURE)(EFI_HTTP_PROTOCOL *, FADAL_HTTP_CONFIG_DATA *);
typedef EFI_STATUS (EFIAPI *FADAL_HTTP_REQUEST)(EFI_HTTP_PROTOCOL *, FADAL_HTTP_TOKEN *);
typedef EFI_STATUS (EFIAPI *FADAL_HTTP_RESPONSE)(EFI_HTTP_PROTOCOL *, FADAL_HTTP_TOKEN *);
typedef EFI_STATUS (EFIAPI *FADAL_HTTP_POLL)(EFI_HTTP_PROTOCOL *);
struct _EFI_HTTP_PROTOCOL {
    VOID *GetModeData;
    FADAL_HTTP_CONFIGURE Configure;
    FADAL_HTTP_REQUEST Request;
    VOID *Cancel;
    FADAL_HTTP_RESPONSE Response;
    FADAL_HTTP_POLL Poll;
};
static EFI_GUID gFadalHttpProtocolGuid = {
    0x7a59b29b, 0x910b, 0x4171, {0x82, 0x42, 0xa8, 0x5a, 0x0d, 0xf2, 0x5b, 0x5b}
};
static EFI_GUID gFadalHttpBindingGuid = {
    0xbdc8e6af, 0xd9bc, 0x4379, {0xa7, 0x2a, 0xe0, 0xc4, 0xe7, 0x5d, 0xae, 0x1c}
};
static EFI_GUID gFadalSimpleNetworkGuid = EFI_SIMPLE_NETWORK_PROTOCOL_GUID;
static EFI_GUID gFadalFileInfoGuid = EFI_FILE_INFO_ID;
static EFI_GUID gFadalRngProtocolGuid = EFI_RNG_PROTOCOL_GUID;
static EFI_GUID gFadalDns4ProtocolGuid = {
    0xae3d28cc, 0xe05b, 0x4fa1, {0xa0, 0x11, 0x7e, 0xb5, 0x5a, 0x3f, 0x14, 0x01}
};
static EFI_GUID gFadalDns4BindingGuid = {
    0xb625b186, 0xe063, 0x44f7, {0x89, 0x05, 0x6a, 0x74, 0xdc, 0x6f, 0x52, 0xb4}
};
static EFI_GUID gFadalIp4Config2Guid = {
    0x5b446ed1, 0xe30b, 0x4faa, {0x87, 0x1a, 0x36, 0x54, 0xec, 0xa3, 0x60, 0x80}
};
#define FADAL_IP4_CONFIG2_DATA_INTERFACE_INFO 0U
#define FADAL_IP4_CONFIG2_DATA_POLICY 1U
#define FADAL_IP4_CONFIG2_POLICY_DHCP 1U
#define FADAL_HTTP_STATUS_200_OK 3U
typedef EFI_STATUS (EFIAPI *FADAL_IP4_CONFIG2_SET_DATA)(VOID *, UINT32, UINTN, VOID *);
typedef EFI_STATUS (EFIAPI *FADAL_IP4_CONFIG2_GET_DATA)(VOID *, UINT32, UINTN *, VOID *);
typedef struct {
    FADAL_IP4_CONFIG2_SET_DATA SetData;
    FADAL_IP4_CONFIG2_GET_DATA GetData;
    VOID *RegisterDataNotify;
    VOID *UnregisterDataNotify;
} FADAL_IP4_CONFIG2_PROTOCOL;
typedef struct {
    CHAR16 Name[32];
    UINT8 IfType;
    UINT32 HwAddressSize;
    EFI_MAC_ADDRESS HwAddress;
    UINT8 StationAddress[4];
    UINT8 SubnetMask[4];
    UINT32 RouteTableSize;
    VOID *RouteTable;
} FADAL_IP4_CONFIG2_INTERFACE_INFO;
typedef struct _FADAL_SERVICE_BINDING FADAL_SERVICE_BINDING;
typedef EFI_STATUS (EFIAPI *FADAL_CREATE_CHILD)(FADAL_SERVICE_BINDING *, EFI_HANDLE *);
typedef EFI_STATUS (EFIAPI *FADAL_DESTROY_CHILD)(FADAL_SERVICE_BINDING *, EFI_HANDLE);
struct _FADAL_SERVICE_BINDING {
    FADAL_CREATE_CHILD CreateChild;
    FADAL_DESTROY_CHILD DestroyChild;
};
typedef struct {
    UINTN DnsServerListCount;
    EFI_IPv4_ADDRESS *DnsServerList;
    BOOLEAN UseDefaultSetting;
    BOOLEAN EnableDnsCache;
    UINT8 Protocol;
    EFI_IPv4_ADDRESS StationIp;
    EFI_IPv4_ADDRESS SubnetMask;
    UINT16 LocalPort;
    UINT32 RetryCount;
    UINT32 RetryInterval;
} FADAL_DNS4_CONFIG_DATA;
typedef struct {
    UINT32 IpCount;
    EFI_IPv4_ADDRESS *IpList;
} FADAL_DNS4_HOST_TO_ADDR_DATA;
typedef struct {
    EFI_EVENT Event;
    EFI_STATUS Status;
    UINT32 RetryCount;
    UINT32 RetryInterval;
    union {
        FADAL_DNS4_HOST_TO_ADDR_DATA *H2AData;
        VOID *Other;
    } RspData;
} FADAL_DNS4_COMPLETION_TOKEN;
typedef struct _FADAL_DNS4_PROTOCOL FADAL_DNS4_PROTOCOL;
typedef EFI_STATUS (EFIAPI *FADAL_DNS4_CONFIGURE)(FADAL_DNS4_PROTOCOL *, FADAL_DNS4_CONFIG_DATA *);
typedef EFI_STATUS (EFIAPI *FADAL_DNS4_HOST_NAME_TO_IP)(FADAL_DNS4_PROTOCOL *, CHAR16 *,
                                                         FADAL_DNS4_COMPLETION_TOKEN *);
typedef EFI_STATUS (EFIAPI *FADAL_DNS4_POLL)(FADAL_DNS4_PROTOCOL *);
struct _FADAL_DNS4_PROTOCOL {
    VOID *GetModeData;
    FADAL_DNS4_CONFIGURE Configure;
    FADAL_DNS4_HOST_NAME_TO_IP HostNameToIp;
    VOID *IpToHostName;
    VOID *GeneralLookUp;
    VOID *UpdateDnsCache;
    FADAL_DNS4_POLL Poll;
    VOID *Cancel;
};
typedef void (*FADAL_UEFI_ENTRY)(FADAL_FRAMEBUFFER *, fadal_uefi_services *);

static void __attribute__((unused)) debug_marker(const char *text) {
    while (*text != '\0') {
        __asm__ volatile ("outb %0, %1" : : "a"((UINT8)*text++), "Nd"((UINT16)0x402));
    }
}
static EFI_FILE_HANDLE g_fadal_root;
static EFI_FILE_HANDLE g_fadal_home;
static EFI_HTTP_PROTOCOL *g_fadal_http;
static EFI_HANDLE g_fadal_http_child;
static FADAL_IP4_CONFIG2_PROTOCOL *g_fadal_ip4_config2;
static EFI_EVENT g_fadal_http_request_event;
static EFI_EVENT g_fadal_http_response_event;
static BOOLEAN g_fadal_http_configured;
static FADAL_DNS4_PROTOCOL *g_fadal_dns4;
static EFI_HANDLE g_fadal_dns4_child;
static volatile BOOLEAN g_fadal_http_request_done;
static volatile BOOLEAN g_fadal_http_response_done;
static volatile UINT32 g_fadal_http_callback_count;
static UINTN g_fadal_snp_interface_count;
static BOOLEAN g_fadal_http_binding_available;
static UINT8 g_fadal_ipv4_station[4];
static UINT8 g_fadal_ipv4_subnet_mask[4];
static BOOLEAN g_fadal_ipv4_configured;
static UINT32 g_fadal_ipv4_route_count;
static UINT32 g_fadal_http_request_count;
static UINT32 g_fadal_http_success_count;
static fadal_uefi_services *g_fadal_services;
static fadal_net_u32 fadal_home_path(const char *path, CHAR16 wide_path[128],
                                     int allow_empty) {
    UINTN input = 0;
    UINTN output = 0;
    UINTN component_start = 0;
    UINTN component_length = 0;
    if (path == NULL || wide_path == NULL) return FADAL_HOME_INVALID_NAME;
    if (path[0] == '\0') {
        if (!allow_empty) return FADAL_HOME_INVALID_NAME;
        wide_path[0] = 0;
        return FADAL_HOME_OK;
    }
    for (;;) {
        UINT8 value = (UINT8)path[input];
        if (value == '\0' || value == '/') {
            if (component_length == 0 || component_length > 47 ||
                (component_length == 1 && path[component_start] == '.') ||
                (component_length == 2 && path[component_start] == '.' &&
                 path[component_start + 1] == '.')) {
                return FADAL_HOME_INVALID_NAME;
            }
            if (value == '\0') break;
            if (output >= 127) return FADAL_HOME_INVALID_NAME;
            wide_path[output++] = L'\\';
            input++;
            component_start = input;
            component_length = 0;
            continue;
        }
        if (output >= 127 || component_length >= 47 ||
            !((value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z') ||
              (value >= '0' && value <= '9') || value == '_' || value == '-' ||
              value == '.')) {
            return FADAL_HOME_INVALID_NAME;
        }
        wide_path[output++] = (CHAR16)value;
        component_length++;
        input++;
    }
    wide_path[output] = 0;
    return FADAL_HOME_OK;
}

static fadal_net_u32 fadal_home_status(EFI_STATUS status) {
    if (status == EFI_SUCCESS) return FADAL_HOME_OK;
    if (status == EFI_NOT_FOUND) return FADAL_HOME_NOT_FOUND;
    if (status == EFI_BUFFER_TOO_SMALL) return FADAL_HOME_TOO_LARGE;
    return FADAL_HOME_FAILED;
}

static fadal_net_u32 fadal_home_init(void) {
    static CHAR16 directory_name[] = L"\\FADALHOME";
    EFI_STATUS status;
    if (g_fadal_root == NULL) return FADAL_HOME_UNAVAILABLE;
    status = uefi_call_wrapper(g_fadal_root->Open, 5, g_fadal_root,
                               &g_fadal_home, directory_name,
                               EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE |
                                   EFI_FILE_MODE_CREATE,
                               EFI_FILE_DIRECTORY);
    if (EFI_ERROR(status) || g_fadal_home == NULL) {
        g_fadal_home = NULL;
        return FADAL_HOME_UNAVAILABLE;
    }
    status = uefi_call_wrapper(g_fadal_home->Flush, 1, g_fadal_home);
    if (EFI_ERROR(status)) {
        uefi_call_wrapper(g_fadal_home->Close, 1, g_fadal_home);
        g_fadal_home = NULL;
        return FADAL_HOME_UNAVAILABLE;
    }
    return FADAL_HOME_OK;
}

static fadal_net_u32 fadal_home_entry_is_directory(EFI_FILE_HANDLE file);

static fadal_net_u32 fadal_home_list(const char *path, char *buffer,
                                     fadal_net_u32 capacity,
                                     fadal_net_u32 *written) {
    UINT8 info_storage[512] __attribute__((aligned(8)));
    UINTN output_size = 0;
    EFI_FILE_HANDLE directory;
    CHAR16 wide_path[128];
    EFI_STATUS status;
    fadal_net_u32 result;
    int owns_directory = 0;
    if (written != NULL) *written = 0;
    if (g_fadal_home == NULL) return FADAL_HOME_UNAVAILABLE;
    if (buffer == NULL || written == NULL || capacity == 0) return FADAL_HOME_TOO_LARGE;
    buffer[0] = '\0';
    result = fadal_home_path(path, wide_path, 1);
    if (result != FADAL_HOME_OK) return result;
    directory = g_fadal_home;
    if (wide_path[0] != 0) {
        status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home,
                                   &directory, wide_path, EFI_FILE_MODE_READ, 0);
        if (EFI_ERROR(status)) return fadal_home_status(status);
        owns_directory = 1;
        result = fadal_home_entry_is_directory(directory);
        if (result != FADAL_HOME_IS_DIRECTORY) {
            if (result == FADAL_HOME_OK) result = FADAL_HOME_NOT_DIRECTORY;
            uefi_call_wrapper(directory->Close, 1, directory);
            return result;
        }
    }
    status = uefi_call_wrapper(directory->SetPosition, 2, directory, 0);
    if (EFI_ERROR(status)) {
        result = fadal_home_status(status);
        goto cleanup;
    }
    for (;;) {
        UINTN info_size = sizeof(info_storage);
        EFI_FILE_INFO *info = (EFI_FILE_INFO *)info_storage;
        UINTN index;
        UINTN name_length = 0;
        UINTN suffix_size;
        int is_directory;
        char ascii_name[48];
        status = uefi_call_wrapper(directory->Read, 3, directory,
                                   &info_size, info_storage);
        if (EFI_ERROR(status)) {
            result = fadal_home_status(status);
            goto cleanup;
        }
        if (info_size == 0) break;
        if (info_size < SIZE_OF_EFI_FILE_INFO + sizeof(CHAR16)) {
            result = FADAL_HOME_FAILED;
            goto cleanup;
        }
        is_directory = (info->Attribute & EFI_FILE_DIRECTORY) != 0;
        while (name_length < 47 && info->FileName[name_length] != 0) {
            if (info->FileName[name_length] > 0x7f) break;
            ascii_name[name_length] = (char)info->FileName[name_length];
            name_length++;
        }
        if (name_length == 0 || info->FileName[name_length] != 0) continue;
        ascii_name[name_length] = '\0';
        if ((name_length == 1 && ascii_name[0] == '.') ||
            (name_length == 2 && ascii_name[0] == '.' && ascii_name[1] == '.')) continue;
        for (index = 0; index < name_length; index++) {
            char value = ascii_name[index];
            if (!((value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z') ||
                  (value >= '0' && value <= '9') || value == '_' || value == '-' || value == '.')) {
                break;
            }
        }
        if (index != name_length) continue;
        suffix_size = is_directory ? 2 : 1;
        if (output_size + name_length + suffix_size >= capacity) {
            result = FADAL_HOME_TOO_LARGE;
            goto cleanup;
        }
        for (index = 0; index < name_length; index++) buffer[output_size++] = ascii_name[index];
        if (is_directory) buffer[output_size++] = '/';
        buffer[output_size++] = '\n';
    }
    buffer[output_size] = '\0';
    *written = (fadal_net_u32)output_size;
    result = FADAL_HOME_OK;
cleanup:
    if (owns_directory) uefi_call_wrapper(directory->Close, 1, directory);
    if (result != FADAL_HOME_OK) {
        buffer[0] = '\0';
        *written = 0;
    }
    return result;
}

static fadal_net_u32 fadal_home_read(const char *name, char *buffer,
                                     fadal_net_u32 capacity,
                                     fadal_net_u32 *read_size) {
    CHAR16 wide_name[128];
    EFI_FILE_HANDLE file = NULL;
    UINTN size = capacity;
    EFI_STATUS status;
    fadal_net_u32 result = fadal_home_path(name, wide_name, 0);
    if (read_size != NULL) *read_size = 0;
    if (result != FADAL_HOME_OK) return result;
    if (g_fadal_home == NULL) return FADAL_HOME_UNAVAILABLE;
    if (buffer == NULL || read_size == NULL || capacity == 0) return FADAL_HOME_TOO_LARGE;
    status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home, &file,
                               wide_name, EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR(status)) return fadal_home_status(status);
    status = uefi_call_wrapper(file->Read, 3, file, &size, buffer);
    uefi_call_wrapper(file->Close, 1, file);
    if (EFI_ERROR(status)) return fadal_home_status(status);
    *read_size = (fadal_net_u32)size;
    return FADAL_HOME_OK;
}

static fadal_net_u32 fadal_home_entry_is_directory(EFI_FILE_HANDLE file) {
    UINT8 info_storage[512] __attribute__((aligned(8)));
    UINTN info_size = sizeof(info_storage);
    EFI_FILE_INFO *info = (EFI_FILE_INFO *)info_storage;
    EFI_STATUS status;
    status = uefi_call_wrapper(file->GetInfo, 4, file, &gFadalFileInfoGuid,
                               &info_size, info_storage);
    if (EFI_ERROR(status)) return fadal_home_status(status);
    if (info_size < SIZE_OF_EFI_FILE_INFO) return FADAL_HOME_FAILED;
    if ((info->Attribute & EFI_FILE_DIRECTORY) != 0) return FADAL_HOME_IS_DIRECTORY;
    return FADAL_HOME_OK;
}

static fadal_net_u32 fadal_home_write(const char *name, const char *buffer,
                                      fadal_net_u32 size) {
    CHAR16 wide_name[128];
    EFI_FILE_HANDLE file = NULL;
    EFI_STATUS status;
    UINTN write_size;
    fadal_net_u32 result = fadal_home_path(name, wide_name, 0);
    if (result != FADAL_HOME_OK) return result;
    if (g_fadal_home == NULL) return FADAL_HOME_UNAVAILABLE;
    if ((buffer == NULL && size != 0) || size > 65536) return FADAL_HOME_TOO_LARGE;
    status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home, &file,
                               wide_name, EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE, 0);
    if (status == EFI_SUCCESS) {
        result = fadal_home_entry_is_directory(file);
        if (result != FADAL_HOME_OK) {
            uefi_call_wrapper(file->Close, 1, file);
            return result;
        }
        status = uefi_call_wrapper(file->Delete, 1, file);
        file = NULL;
        if (status != EFI_SUCCESS) return fadal_home_status(status);
    } else if (status != EFI_NOT_FOUND) {
        return fadal_home_status(status);
    }
    status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home, &file,
                               wide_name, EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE |
                                   EFI_FILE_MODE_CREATE,
                               0);
    if (EFI_ERROR(status)) return fadal_home_status(status);
    write_size = size;
    if (size != 0) {
        status = uefi_call_wrapper(file->Write, 3, file, &write_size, (VOID *)buffer);
        if (!EFI_ERROR(status) && write_size != size) status = EFI_DEVICE_ERROR;
    }
    if (!EFI_ERROR(status)) status = uefi_call_wrapper(file->Flush, 1, file);
    uefi_call_wrapper(file->Close, 1, file);
    return fadal_home_status(status);
}

static fadal_net_u32 fadal_home_delete(const char *name) {
    CHAR16 wide_name[128];
    EFI_FILE_HANDLE file = NULL;
    EFI_STATUS status;
    fadal_net_u32 result = fadal_home_path(name, wide_name, 0);
    if (result != FADAL_HOME_OK) return result;
    if (g_fadal_home == NULL) return FADAL_HOME_UNAVAILABLE;
    status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home, &file,
                               wide_name, EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE, 0);
    if (EFI_ERROR(status)) return fadal_home_status(status);
    result = fadal_home_entry_is_directory(file);
    if (result != FADAL_HOME_OK) {
        uefi_call_wrapper(file->Close, 1, file);
        return result;
    }
    status = uefi_call_wrapper(file->Delete, 1, file);
    file = NULL;
    if (status != EFI_SUCCESS) return fadal_home_status(status);
    status = uefi_call_wrapper(g_fadal_home->Flush, 1, g_fadal_home);
    return fadal_home_status(status);
}

static fadal_net_u32 fadal_home_is_directory(const char *path) {
    CHAR16 wide_path[128];
    EFI_FILE_HANDLE directory = NULL;
    EFI_STATUS status;
    fadal_net_u32 result = fadal_home_path(path, wide_path, 1);
    if (result != FADAL_HOME_OK) return result;
    if (g_fadal_home == NULL) return FADAL_HOME_UNAVAILABLE;
    if (wide_path[0] == 0) return FADAL_HOME_OK;
    status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home,
                               &directory, wide_path, EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR(status)) return fadal_home_status(status);
    result = fadal_home_entry_is_directory(directory);
    uefi_call_wrapper(directory->Close, 1, directory);
    if (result == FADAL_HOME_IS_DIRECTORY) return FADAL_HOME_OK;
    if (result == FADAL_HOME_OK) return FADAL_HOME_NOT_DIRECTORY;
    return result;
}

static fadal_net_u32 fadal_home_mkdir(const char *path) {
    CHAR16 wide_path[128];
    EFI_FILE_HANDLE directory = NULL;
    EFI_STATUS status;
    fadal_net_u32 result = fadal_home_path(path, wide_path, 0);
    if (result != FADAL_HOME_OK) return result;
    if (g_fadal_home == NULL) return FADAL_HOME_UNAVAILABLE;
    status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home,
                               &directory, wide_path,
                               EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE, 0);
    if (status == EFI_SUCCESS) {
        uefi_call_wrapper(directory->Close, 1, directory);
        return FADAL_HOME_ALREADY_EXISTS;
    }
    if (status != EFI_NOT_FOUND) return fadal_home_status(status);
    status = uefi_call_wrapper(g_fadal_home->Open, 5, g_fadal_home,
                               &directory, wide_path,
                               EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE |
                                   EFI_FILE_MODE_CREATE,
                               EFI_FILE_DIRECTORY);
    if (EFI_ERROR(status)) return fadal_home_status(status);
    result = fadal_home_entry_is_directory(directory);
    if (result != FADAL_HOME_IS_DIRECTORY) {
        uefi_call_wrapper(directory->Close, 1, directory);
        return result == FADAL_HOME_OK ? FADAL_HOME_FAILED : result;
    }
    status = uefi_call_wrapper(directory->Flush, 1, directory);
    uefi_call_wrapper(directory->Close, 1, directory);
    if (!EFI_ERROR(status)) status = uefi_call_wrapper(g_fadal_home->Flush, 1, g_fadal_home);
    return fadal_home_status(status);
}

static char fadal_ascii_lower(char value) {
    return value >= 'A' && value <= 'Z' ? (char)(value - 'A' + 'a') : value;
}

static VOID EFIAPI fadal_http_event_notify(EFI_EVENT event, VOID *context) {
    (void)context;
    g_fadal_http_callback_count++;
    if (event == g_fadal_http_request_event) g_fadal_http_request_done = TRUE;
    if (event == g_fadal_http_response_event) g_fadal_http_response_done = TRUE;
}

static VOID EFIAPI fadal_dns_event_notify(EFI_EVENT event, VOID *context) {
    (void)event;
    if (context != NULL) *(BOOLEAN *)context = TRUE;
}

static UINTN fadal_protocol_handle_count(EFI_GUID *protocol_guid) {
    EFI_HANDLE *handles = NULL;
    UINTN count = 0;
    EFI_STATUS status = uefi_call_wrapper(BS->LocateHandleBuffer, 5,
                                          ByProtocol, protocol_guid, NULL,
                                          &count, &handles);
    if (EFI_ERROR(status)) return 0;
    if (handles != NULL) uefi_call_wrapper(BS->FreePool, 1, handles);
    return count;
}

static EFI_STATUS fadal_dns4_probe(FADAL_SERVICE_BINDING *binding,
                                   EFI_HANDLE image,
                                   BOOLEAN *lookup_succeeded) {
    FADAL_DNS4_CONFIG_DATA config = {0};
    EFI_STATUS status;
    if (lookup_succeeded == NULL) return EFI_INVALID_PARAMETER;
    *lookup_succeeded = FALSE;
    if (g_fadal_dns4 == NULL && binding == NULL) return EFI_NOT_FOUND;
    if (g_fadal_dns4 == NULL) {
        status = uefi_call_wrapper(binding->CreateChild, 2, binding,
                                   &g_fadal_dns4_child);
        Print(L"UEFI network audit: EFI_DNS4 CreateChild status=%r\r\n", status);
        if (EFI_ERROR(status)) return status;
        status = uefi_call_wrapper(BS->OpenProtocol, 6, g_fadal_dns4_child,
                                   &gFadalDns4ProtocolGuid, (VOID **)&g_fadal_dns4,
                                   image, NULL, EFI_OPEN_PROTOCOL_GET_PROTOCOL);
        Print(L"UEFI network audit: EFI_DNS4 OpenProtocol status=%r\r\n", status);
        if (EFI_ERROR(status)) {
            g_fadal_dns4 = NULL;
            return status;
        }
    }
    config.DnsServerListCount = 0;
    config.DnsServerList = NULL;
    config.UseDefaultSetting = TRUE;
    config.EnableDnsCache = TRUE;
    config.Protocol = 17;
    config.LocalPort = 0;
    config.RetryCount = 1;
    config.RetryInterval = 2;
    status = uefi_call_wrapper(g_fadal_dns4->Configure, 2, g_fadal_dns4, &config);
    Print(L"UEFI network audit: EFI_DNS4 Configure status=%r (DHCP DNS)\r\n", status);
    if (EFI_ERROR(status)) return status;
    return EFI_SUCCESS;
}

static EFI_STATUS fadal_dns4_resolve(const CHAR16 *hostname, UINT8 address[4]) {
    FADAL_DNS4_COMPLETION_TOKEN token;
    FADAL_DNS4_CONFIG_DATA config = {0};
    FADAL_DNS4_HOST_TO_ADDR_DATA *data;
    UINTN index;
    EFI_STATUS status;
    volatile BOOLEAN dns_done = FALSE;
    if (g_fadal_dns4 == NULL || hostname == NULL || address == NULL) {
        Print(L"UEFI DNS4 HostNameToIp unavailable: protocol=%p hostname=%p address=%p\r\n",
              g_fadal_dns4, hostname, address);
        return EFI_NOT_FOUND;
    }
    config.DnsServerListCount = 0;
    config.DnsServerList = NULL;
    config.UseDefaultSetting = TRUE;
    config.EnableDnsCache = TRUE;
    config.Protocol = 17;
    config.LocalPort = 0;
    config.RetryCount = 1;
    config.RetryInterval = 2;
    status = uefi_call_wrapper(g_fadal_dns4->Configure, 2, g_fadal_dns4, &config);
    Print(L"UEFI DNS4 resolve Configure status=%r\r\n", status);
    if (EFI_ERROR(status)) return status;
    SetMem(&token, sizeof(token), 0);
    token.Status = EFI_NOT_READY;
    status = uefi_call_wrapper(BS->CreateEvent, 6, EVT_NOTIFY_SIGNAL, TPL_NOTIFY,
                               fadal_dns_event_notify, (VOID *)&dns_done, &token.Event);
    Print(L"UEFI DNS4 resolve CreateEvent status=%r\r\n", status);
    if (EFI_ERROR(status)) return status;
    status = uefi_call_wrapper(g_fadal_dns4->HostNameToIp, 3,
                               g_fadal_dns4, (CHAR16 *)hostname, &token);
    Print(L"UEFI DNS4 HostNameToIp submit status=%r\r\n", status);
    if (!EFI_ERROR(status)) {
        for (index = 0; index < 10000 && !dns_done; index++) {
            status = uefi_call_wrapper(g_fadal_dns4->Poll, 1, g_fadal_dns4);
            if (EFI_ERROR(status) && index < 3) {
                Print(L"UEFI DNS4 Poll status=%r\r\n", status);
            }
            uefi_call_wrapper(BS->Stall, 1, 1000);
        }
        status = !dns_done ? EFI_TIMEOUT : token.Status;
        data = token.RspData.H2AData;
        Print(L"UEFI DNS4 HostNameToIp completion status=%r data=%p ip_count=%u done=%u\r\n",
              status, data, data == NULL ? 0U : data->IpCount, dns_done ? 1U : 0U);
    }
    data = token.RspData.H2AData;
    if (!EFI_ERROR(status) && data != NULL && data->IpCount != 0 && data->IpList != NULL) {
        address[0] = data->IpList[0].Addr[0];
        address[1] = data->IpList[0].Addr[1];
        address[2] = data->IpList[0].Addr[2];
        address[3] = data->IpList[0].Addr[3];
    } else if (!EFI_ERROR(status)) {
        status = EFI_NOT_FOUND;
    }
    if (data != NULL && data->IpList != NULL) {
        uefi_call_wrapper(BS->FreePool, 1, data->IpList);
    }
    if (data != NULL) uefi_call_wrapper(BS->FreePool, 1, data);
    if (token.Event != NULL) uefi_call_wrapper(BS->CloseEvent, 1, token.Event);
    return status;
}

static BOOLEAN fadal_parse_ipv4(const char *text, UINT8 address[4]) {
    UINTN octet = 0;
    UINTN value = 0;
    UINTN digits = 0;
    if (text == NULL || address == NULL) return FALSE;
    while (*text != '\0') {
        if (*text >= '0' && *text <= '9') {
            value = value * 10U + (UINTN)(*text - '0');
            if (value > 255U) return FALSE;
            digits++;
        } else if (*text == '.' && digits != 0 && octet < 3) {
            address[octet++] = (UINT8)value;
            value = 0;
            digits = 0;
        } else {
            return FALSE;
        }
        text++;
    }
    if (octet != 3 || digits == 0) return FALSE;
    address[3] = (UINT8)value;
    return TRUE;
}

static UINTN fadal_ascii_to_wide(const char *source, CHAR16 *target, UINTN capacity) {
    UINTN length = 0;
    if (source == NULL || target == NULL || capacity == 0) return 0;
    while (source[length] != '\0' && length + 1 < capacity) {
        target[length] = (CHAR16)(UINT8)source[length];
        length++;
    }
    if (source[length] != '\0') return 0;
    target[length] = 0;
    return length;
}

static BOOLEAN fadal_ipv4_is_configured(const UINT8 address[4]) {
    return address[0] != 0 || address[1] != 0 || address[2] != 0 || address[3] != 0;
}

static void fadal_sync_network_services(void) {
    UINTN index;
    if (g_fadal_services == NULL) return;
    g_fadal_services->ipv4_configured = g_fadal_ipv4_configured ? 1U : 0U;
    g_fadal_services->ipv4_route_count = (fadal_net_u32)g_fadal_ipv4_route_count;
    g_fadal_services->http_request_count = (fadal_net_u32)g_fadal_http_request_count;
    g_fadal_services->http_success_count = (fadal_net_u32)g_fadal_http_success_count;
    for (index = 0; index < 4; index++) {
        g_fadal_services->ipv4_address[index] = g_fadal_ipv4_station[index];
        g_fadal_services->ipv4_subnet_mask[index] = g_fadal_ipv4_subnet_mask[index];
    }
}

static void fadal_record_ipv4(const FADAL_IP4_CONFIG2_INTERFACE_INFO *interface_info) {
    UINTN index;
    if (interface_info == NULL) return;
    g_fadal_ipv4_route_count = interface_info->RouteTableSize;
    if (fadal_ipv4_is_configured(interface_info->StationAddress)) {
        for (index = 0; index < 4; index++) {
            g_fadal_ipv4_station[index] = interface_info->StationAddress[index];
            g_fadal_ipv4_subnet_mask[index] = interface_info->SubnetMask[index];
        }
        g_fadal_ipv4_configured = TRUE;
    }
    fadal_sync_network_services();
}

static EFI_STATUS fadal_ip4_prepare_dhcp(void) {
    union {
        UINT64 alignment;
        UINT8 bytes[512];
    } interface_buffer = {0};
    FADAL_IP4_CONFIG2_INTERFACE_INFO *interface_info =
        (FADAL_IP4_CONFIG2_INTERFACE_INFO *)interface_buffer.bytes;
    UINT32 policy = FADAL_IP4_CONFIG2_POLICY_DHCP;
    UINTN data_size = sizeof(interface_buffer.bytes);
    UINTN attempt;
    EFI_STATUS status;
    if (g_fadal_ip4_config2 == NULL) return EFI_NOT_FOUND;
    status = uefi_call_wrapper(g_fadal_ip4_config2->GetData, 4,
                               g_fadal_ip4_config2,
                               FADAL_IP4_CONFIG2_DATA_INTERFACE_INFO,
                               &data_size, interface_info);
    if (!EFI_ERROR(status) && fadal_ipv4_is_configured(interface_info->StationAddress)) {
        fadal_record_ipv4(interface_info);
        Print(L"UEFI IPv4 station already configured: %u.%u.%u.%u\r\n",
              interface_info->StationAddress[0], interface_info->StationAddress[1],
              interface_info->StationAddress[2], interface_info->StationAddress[3]);
        return EFI_SUCCESS;
    }
    if (EFI_ERROR(status) && status != EFI_NOT_READY && status != EFI_NOT_FOUND) {
        Print(L"UEFI IPv4 interface query failed: %r (size=%lu)\r\n", status, data_size);
        return status;
    }
    Print(L"UEFI IPv4 station address absent; requesting DHCP policy\r\n");
    status = uefi_call_wrapper(g_fadal_ip4_config2->SetData, 4,
                               g_fadal_ip4_config2, FADAL_IP4_CONFIG2_DATA_POLICY,
                               sizeof(policy), &policy);
    Print(L"UEFI IPv4 DHCP policy SetData status=%r\r\n", status);
    if (EFI_ERROR(status) && status != EFI_NOT_READY) return status;
    for (attempt = 0; attempt < 100; attempt++) {
        data_size = sizeof(interface_buffer.bytes);
        status = uefi_call_wrapper(g_fadal_ip4_config2->GetData, 4,
                                   g_fadal_ip4_config2,
                                   FADAL_IP4_CONFIG2_DATA_INTERFACE_INFO,
                                   &data_size, interface_info);
        if (!EFI_ERROR(status) && fadal_ipv4_is_configured(interface_info->StationAddress)) {
            fadal_record_ipv4(interface_info);
            Print(L"UEFI IPv4 DHCP station=%u.%u.%u.%u mask=%u.%u.%u.%u\r\n",
                  interface_info->StationAddress[0], interface_info->StationAddress[1],
                  interface_info->StationAddress[2], interface_info->StationAddress[3],
                  interface_info->SubnetMask[0], interface_info->SubnetMask[1],
                  interface_info->SubnetMask[2], interface_info->SubnetMask[3]);
            return EFI_SUCCESS;
        }
        if (EFI_ERROR(status) && status != EFI_NOT_READY && status != EFI_NOT_FOUND) {
            Print(L"UEFI IPv4 DHCP query failed: %r (size=%lu)\r\n", status, data_size);
            return status;
        }
        uefi_call_wrapper(BS->Stall, 1, 100000);
    }
    Print(L"UEFI IPv4 DHCP timeout; no station address acquired\r\n");
    return EFI_TIMEOUT;
}

static fadal_net_u32 fadal_http_download(const char *url, const char *name) {
    CHAR16 wide_url[256];
    CHAR16 resolved_url[256];
    CHAR16 wide_name[128];
    CHAR16 wide_host[128];
    char host[128];
    UINTN url_length = 0;
    UINTN name_length = 0;
    UINTN host_length = 0;
    UINTN path_offset;
    UINTN index;
    UINTN failure_stage = 0;
    UINT8 resolved_ip[4] = {0};
    BOOLEAN hostname_url = FALSE;
    EFI_STATUS status;
    volatile EFI_STATUS *request_status;
    volatile EFI_STATUS *response_status;
    VOID *buffer = NULL;
    UINTN buffer_size = 65536;
    UINTN write_size;
    FADAL_HTTP_REQUEST_DATA request_data;
    FADAL_HTTP_RESPONSE_DATA response_data;
    FADAL_HTTP_HEADER request_headers[2];
    FADAL_HTTP_MESSAGE request_message;
    FADAL_HTTP_MESSAGE response_message;
    FADAL_HTTP_TOKEN request_token;
    FADAL_HTTP_TOKEN response_token;
    FADAL_HTTP_CONFIG_DATA config_data;
    FADAL_HTTPV4_ACCESS_POINT access_point;
    Print(L"UEFI HTTP GET: download entry\r\n");
    if (g_fadal_http == NULL || g_fadal_home == NULL || url == NULL || name == NULL) return 0;
    while (url[url_length] != '\0' && url_length + 1 < sizeof(wide_url) / sizeof(wide_url[0])) url_length++;
    while (name[name_length] != '\0' && name_length + 1 < sizeof(wide_name) / sizeof(wide_name[0])) name_length++;
    if (url[url_length] != '\0' || name[name_length] != '\0' || url_length < 7 ||
        fadal_ascii_lower(url[0]) != 'h' || fadal_ascii_lower(url[1]) != 't' ||
        fadal_ascii_lower(url[2]) != 't' || fadal_ascii_lower(url[3]) != 'p' ||
        url[4] != ':' || url[5] != '/' || url[6] != '/') return 0;
    if (fadal_home_path(name, wide_name, 0) != FADAL_HOME_OK) return 0;
    path_offset = 7;
    while (path_offset < url_length && url[path_offset] != '/' &&
           url[path_offset] != ':' && host_length + 1 < sizeof(host)) {
        host[host_length++] = url[path_offset++];
    }
    host[host_length] = '\0';
    if (host_length == 0 || fadal_ascii_to_wide(host, wide_host,
                                                sizeof(wide_host) / sizeof(wide_host[0])) == 0) return 0;
    if (!fadal_parse_ipv4(host, resolved_ip)) {
        hostname_url = TRUE;
        Print(L"UEFI HTTP GET: resolving hostname %s\r\n", wide_host);
        status = g_fadal_dns4 == NULL ? EFI_NOT_FOUND :
                 fadal_dns4_resolve(wide_host, resolved_ip);
        if (EFI_ERROR(status)) {
            Print(L"UEFI HTTP GET: DNS lookup failed for %s: %r\r\n", wide_host, status);
            return 0;
        }
    }
    g_fadal_http_request_count++;
    fadal_sync_network_services();
    if (hostname_url) {
        UINTN resolved_length = SPrint(resolved_url, sizeof(resolved_url),
                                       L"http://%u.%u.%u.%u%s",
                                       resolved_ip[0], resolved_ip[1], resolved_ip[2],
                                       resolved_ip[3], url + path_offset);
        if (resolved_length == 0 || resolved_length >= sizeof(resolved_url) / sizeof(resolved_url[0])) return 0;
        for (index = 0; index <= resolved_length; index++) wide_url[index] = resolved_url[index];
    } else {
        for (index = 0; index < url_length; index++) wide_url[index] = (CHAR16)(UINT8)url[index];
        wide_url[url_length] = 0;
    }
    status = fadal_ip4_prepare_dhcp();
    if (EFI_ERROR(status)) {
        Print(L"UEFI HTTP GET blocked: IPv4 configuration failed: %r\r\n", status);
        return 0;
    }
    config_data.HttpVersion = 1;
    config_data.TimeOutMillisec = 5000;
    config_data.LocalAddressIsIPv6 = FALSE;
    access_point.UseDefaultAddress = TRUE;
    access_point.LocalPort = 0;
    config_data.AccessPoint = &access_point;
    request_data.Method = 0;
    request_data.Url = wide_url;
    request_headers[0].FieldName = (CHAR8 *)"Accept";
    request_headers[0].FieldValue = (CHAR8 *)"*/*";
    request_headers[1].FieldName = (CHAR8 *)"Host";
    request_headers[1].FieldValue = (CHAR8 *)host;
    request_message.Data.Request = &request_data;
    request_message.HeaderCount = 2;
    request_message.Headers = request_headers;
    request_message.BodyLength = 0;
    request_message.Body = NULL;
    request_token.Event = NULL;
    response_token.Event = NULL;
    response_data.StatusCode = 0;
    g_fadal_http_request_event = NULL;
    g_fadal_http_response_event = NULL;
    g_fadal_http_request_done = FALSE;
    g_fadal_http_response_done = FALSE;
    g_fadal_http_callback_count = 0;
    failure_stage = 1;
    status = uefi_call_wrapper(BS->CreateEvent, 6, EVT_NOTIFY_SIGNAL, TPL_CALLBACK,
                               fadal_http_event_notify, NULL,
                               &request_token.Event);
    if (EFI_ERROR(status)) goto cleanup;
    g_fadal_http_request_event = request_token.Event;
    request_token.Status = EFI_NOT_READY;
    request_status = &request_token.Status;
    request_token.Message = &request_message;
    response_message.Data.Response = &response_data;
    response_message.HeaderCount = 0;
    response_message.Headers = NULL;
    response_message.BodyLength = buffer_size;
    response_message.Body = NULL;
    failure_stage = 2;
    status = uefi_call_wrapper(BS->CreateEvent, 6, EVT_NOTIFY_SIGNAL, TPL_CALLBACK,
                               fadal_http_event_notify, NULL,
                               &response_token.Event);
    if (EFI_ERROR(status)) goto cleanup;
    g_fadal_http_response_event = response_token.Event;
    response_token.Status = EFI_NOT_READY;
    response_status = &response_token.Status;
    response_token.Message = &response_message;
    failure_stage = 3;
    status = uefi_call_wrapper(BS->AllocatePool, 3, EfiBootServicesData, buffer_size, &buffer);
    if (EFI_ERROR(status)) goto cleanup;
    response_message.Body = buffer;
    if (!g_fadal_http_configured) {
        failure_stage = 4;
        status = uefi_call_wrapper(g_fadal_http->Configure, 2, g_fadal_http,
                                   &config_data);
        if (EFI_ERROR(status)) goto cleanup;
        g_fadal_http_configured = TRUE;
    }
    failure_stage = 5;
    status = uefi_call_wrapper(g_fadal_http->Request, 2, g_fadal_http, &request_token);
    if (EFI_ERROR(status)) goto cleanup;
    failure_stage = 6;
    for (index = 0; index < 10000 && !g_fadal_http_request_done &&
         *request_status == EFI_NOT_READY; index++) {
        uefi_call_wrapper(g_fadal_http->Poll, 1, g_fadal_http);
        uefi_call_wrapper(BS->Stall, 1, 1000);
    }
    Print(L"UEFI HTTP Request completion: event=%u callbacks=%u token=%r\r\n",
          g_fadal_http_request_done, g_fadal_http_callback_count, *request_status);
    if (*request_status == EFI_NOT_READY) {
        status = EFI_TIMEOUT;
        goto cleanup;
    }
    if (EFI_ERROR(*request_status)) {
        status = *request_status;
        goto cleanup;
    }
    failure_stage = 7;
    status = uefi_call_wrapper(g_fadal_http->Response, 2, g_fadal_http, &response_token);
    if (EFI_ERROR(status)) goto cleanup;
    failure_stage = 8;
    for (index = 0; index < 10000 && !g_fadal_http_response_done &&
         *response_status == EFI_NOT_READY; index++) {
        uefi_call_wrapper(g_fadal_http->Poll, 1, g_fadal_http);
        uefi_call_wrapper(BS->Stall, 1, 1000);
    }
    Print(L"UEFI HTTP Response completion: event=%u callbacks=%u token=%r HTTP=%u\r\n",
          g_fadal_http_response_done, g_fadal_http_callback_count, *response_status,
          response_data.StatusCode);
    if (*response_status == EFI_NOT_READY) {
        status = EFI_TIMEOUT;
        goto cleanup;
    }
    if (EFI_ERROR(*response_status)) {
        status = *response_status;
        goto cleanup;
    }
    if (response_data.StatusCode != FADAL_HTTP_STATUS_200_OK) {
        failure_stage = 9;
        status = EFI_SUCCESS;
        goto cleanup;
    }
    write_size = response_message.BodyLength;
    failure_stage = 10;
    if (write_size == 0 || write_size > buffer_size ||
        fadal_home_write(name, (const char *)buffer, (fadal_net_u32)write_size) != FADAL_HOME_OK) {
        status = EFI_DEVICE_ERROR;
        goto cleanup;
    }
    if (request_token.Event != NULL) uefi_call_wrapper(BS->CloseEvent, 1, request_token.Event);
    if (response_token.Event != NULL) uefi_call_wrapper(BS->CloseEvent, 1, response_token.Event);
    uefi_call_wrapper(BS->FreePool, 1, buffer);
    g_fadal_http_success_count++;
    fadal_sync_network_services();
    Print(L"UEFI HTTP GET: HTTP 200, saved %lu bytes\r\n", write_size);
    return (fadal_net_u32)write_size;
cleanup:
    if (failure_stage != 0) {
        Print(L"UEFI HTTP GET diagnostic: stage=%lu status=%r HTTP=%u\r\n",
              failure_stage, status, response_data.StatusCode);
    }
    if (request_token.Event != NULL) uefi_call_wrapper(BS->CloseEvent, 1, request_token.Event);
    if (response_token.Event != NULL) uefi_call_wrapper(BS->CloseEvent, 1, response_token.Event);
    if (buffer != NULL) uefi_call_wrapper(BS->FreePool, 1, buffer);
    return 0;
}

static BOOLEAN valid_memory_layout(const FADAL_MEMORY_LAYOUT *layout,
                                   UINTN file_size, UINTN memory_size,
                                   UINT64 entry_offset) {
    const UINT32 page = FADAL_PAGE_SIZE;
    if (layout->magic != FADAL_LAYOUT_MAGIC ||
        layout->version != FADAL_LAYOUT_VERSION ||
        layout->memory_end != memory_size ||
        layout->text_start < page || layout->text_start % page != 0 ||
        layout->text_end % page != 0 || layout->rodata_start % page != 0 ||
        layout->rodata_end % page != 0 || layout->data_start % page != 0 ||
        layout->data_end % page != 0 || layout->bss_start % page != 0 ||
        layout->memory_end % page != 0 ||
        layout->text_start >= layout->text_end ||
        layout->text_end != layout->rodata_start ||
        layout->rodata_start >= layout->rodata_end ||
        layout->rodata_end != layout->data_start ||
        layout->data_start >= layout->data_end ||
        layout->data_end != layout->bss_start ||
        layout->bss_start >= layout->memory_end ||
        entry_offset < layout->text_start || entry_offset >= layout->text_end ||
        layout->data_end != file_size) {
        return FALSE;
    }
    return TRUE;
}

static VOID payload_page_permissions(const FADAL_MEMORY_LAYOUT *layout,
                                     UINT64 offset,
                                     UINT64 *set_flags,
                                     UINT64 *clear_flags) {
    if (offset < layout->text_start) {
        *set_flags = FADAL_X86_PTE_NX;
        *clear_flags = FADAL_X86_PTE_WRITE;
    } else if (offset < layout->text_end) {
        *set_flags = 0;
        *clear_flags = FADAL_X86_PTE_WRITE | FADAL_X86_PTE_NX;
    } else if (offset < layout->data_start) {
        *set_flags = FADAL_X86_PTE_NX;
        *clear_flags = FADAL_X86_PTE_WRITE;
    } else {
        *set_flags = FADAL_X86_PTE_WRITE | FADAL_X86_PTE_NX;
        *clear_flags = 0;
    }
}

static EFI_STATUS read_payload(EFI_FILE_HANDLE root, VOID **payload,
                               UINTN *file_size_out, UINTN *memory_size_out,
                               UINT64 *entry_offset,
                               FADAL_MEMORY_LAYOUT *layout_out,
                               BOOLEAN *has_layout_out) {
    EFI_FILE_HANDLE file = NULL;
    EFI_FILE_INFO *info = NULL;
    UINTN info_size = 0;
    UINTN read_size;
    UINTN file_size;
    UINTN memory_size;
    UINTN allocation_pages;
    UINTN allocation_bytes;
    EFI_PHYSICAL_ADDRESS allocation_base = 0;
    EFI_STATUS status;
    FADAL_UEFI_HEADER header;

    status = uefi_call_wrapper(root->Open, 5, root, &file,
                               L"\\FADAL.KRN", EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR(status)) {
        return status;
    }

    status = uefi_call_wrapper(file->GetInfo, 4, file, &gEfiFileInfoGuid,
                               &info_size, NULL);
    if (status != EFI_BUFFER_TOO_SMALL || info_size == 0) {
        uefi_call_wrapper(file->Close, 1, file);
        return EFI_LOAD_ERROR;
    }
    status = uefi_call_wrapper(BS->AllocatePool, 3, EfiLoaderData, info_size,
                               (VOID **)&info);
    if (EFI_ERROR(status)) {
        uefi_call_wrapper(file->Close, 1, file);
        return status;
    }
    status = uefi_call_wrapper(file->GetInfo, 4, file, &gEfiFileInfoGuid,
                               &info_size, info);
    if (EFI_ERROR(status) || info->FileSize < sizeof(header) ||
        info->FileSize > FADAL_UEFI_MAX_IMAGE) {
        uefi_call_wrapper(BS->FreePool, 1, info);
        uefi_call_wrapper(file->Close, 1, file);
        return EFI_LOAD_ERROR;
    }

    file_size = (UINTN)info->FileSize;
    read_size = sizeof(header);
    status = uefi_call_wrapper(file->Read, 3, file, &read_size, &header);
    if (EFI_ERROR(status) || read_size != sizeof(header)) {
        uefi_call_wrapper(BS->FreePool, 1, info);
        uefi_call_wrapper(file->Close, 1, file);
        return EFI_LOAD_ERROR;
    }
    if (header.magic != FADAL_UEFI_MAGIC ||
        (header.version != FADAL_UEFI_VERSION_LEGACY &&
         header.version != FADAL_UEFI_VERSION_CURRENT) ||
        header.header_size != sizeof(header) ||
        header.memory_size < file_size ||
        header.memory_size > FADAL_UEFI_MAX_IMAGE ||
        header.entry_offset < header.header_size ||
        header.entry_offset >= file_size) {
        uefi_call_wrapper(BS->FreePool, 1, info);
        uefi_call_wrapper(file->Close, 1, file);
        return EFI_UNSUPPORTED;
    }
    memory_size = (UINTN)header.memory_size;
    status = uefi_call_wrapper(file->SetPosition, 2, file, 0);
    if (EFI_ERROR(status)) {
        uefi_call_wrapper(BS->FreePool, 1, info);
        uefi_call_wrapper(file->Close, 1, file);
        return EFI_LOAD_ERROR;
    }
    allocation_pages = (memory_size + FADAL_PAGE_SIZE - 1U) / FADAL_PAGE_SIZE;
    allocation_bytes = allocation_pages * FADAL_PAGE_SIZE;
    status = uefi_call_wrapper(BS->AllocatePages, 4, AllocateAnyPages,
                               EfiLoaderData, allocation_pages, &allocation_base);
    if (EFI_ERROR(status)) {
        uefi_call_wrapper(BS->FreePool, 1, info);
        uefi_call_wrapper(file->Close, 1, file);
        return status;
    }
    *payload = (VOID *)(UINTN)allocation_base;
    SetMem(*payload, allocation_bytes, 0);
    read_size = file_size;
    status = uefi_call_wrapper(file->Read, 3, file, &read_size, *payload);
    uefi_call_wrapper(file->Close, 1, file);
    uefi_call_wrapper(BS->FreePool, 1, info);
    if (EFI_ERROR(status) || read_size != file_size) {
        uefi_call_wrapper(BS->FreePages, 2, allocation_base, allocation_pages);
        *payload = NULL;
        return EFI_LOAD_ERROR;
    }

    *has_layout_out = FALSE;
    SetMem(layout_out, sizeof(*layout_out), 0);
    if (header.version == FADAL_UEFI_VERSION_CURRENT) {
        if (file_size < sizeof(header) + sizeof(*layout_out)) {
            uefi_call_wrapper(BS->FreePages, 2, allocation_base, allocation_pages);
            *payload = NULL;
            return EFI_UNSUPPORTED;
        }
        CopyMem(layout_out, (UINT8 *)*payload + sizeof(header), sizeof(*layout_out));
        if (!valid_memory_layout(layout_out, file_size, memory_size, header.entry_offset)) {
            uefi_call_wrapper(BS->FreePages, 2, allocation_base, allocation_pages);
            *payload = NULL;
            return EFI_UNSUPPORTED;
        }
        *has_layout_out = TRUE;
    }

    *file_size_out = file_size;
    *memory_size_out = memory_size;
    *entry_offset = header.entry_offset;
    return EFI_SUCCESS;
}

static EFI_STATUS protect_payload_pages(VOID *payload, UINTN memory_size,
                                        const FADAL_MEMORY_LAYOUT *layout) {
    UINTN page_count;
    UINTN page_index;
    UINTN changed_pages = 0;
    UINTN map_bytes;
    UINT64 base = (UINT64)(UINTN)payload;
    FADAL_X86_PAGE_MAPPING *mappings = NULL;
    FADAL_X86_PAGE_TABLE_CONTEXT context;
    EFI_STATUS status;

    if ((memory_size % FADAL_PAGE_SIZE) != 0 ||
        layout->memory_end != memory_size) {
        return EFI_UNSUPPORTED;
    }
    status = fadal_x86_enable_nx();
    if (EFI_ERROR(status)) return status;

    page_count = memory_size / FADAL_PAGE_SIZE;
    map_bytes = page_count * sizeof(*mappings);
    status = uefi_call_wrapper(BS->AllocatePool, 3, EfiLoaderData,
                               map_bytes, (VOID **)&mappings);
    if (EFI_ERROR(status)) return status;
    SetMem(mappings, map_bytes, 0);
    SetMem(&context, sizeof(context), 0);

    /* Resolve every leaf first. If a mapping is unsupported, restore any
       large-page splits before changing a single payload permission. */
    for (page_index = 0; page_index < page_count; page_index++) {
        UINT64 page_address = base + (UINT64)page_index * FADAL_PAGE_SIZE;
        UINT64 set_flags;
        UINT64 clear_flags;
        status = fadal_x86_walk_page(BS, &context, page_address,
                                     &mappings[page_index]);
        if (!EFI_ERROR(status)) {
            payload_page_permissions(layout,
                                     (UINT64)page_index * FADAL_PAGE_SIZE,
                                     &set_flags, &clear_flags);
            status = fadal_x86_check_page_permissions(&mappings[page_index],
                                                     set_flags, clear_flags);
        }
        if (EFI_ERROR(status)) {
            fadal_x86_restore_splits(BS, &context);
            uefi_call_wrapper(BS->FreePool, 1, mappings);
            return status;
        }
    }

    fadal_x86_enable_write_protect();
    for (page_index = 0; page_index < page_count; page_index++) {
        UINT64 offset = (UINT64)page_index * FADAL_PAGE_SIZE;
        UINT64 set_flags;
        UINT64 clear_flags;
        payload_page_permissions(layout, offset, &set_flags, &clear_flags);
        status = fadal_x86_set_page_permissions(&mappings[page_index],
                                                set_flags, clear_flags);
        if (EFI_ERROR(status)) {
            fadal_x86_restore_leaf_permissions(mappings, changed_pages);
            fadal_x86_restore_splits(BS, &context);
            uefi_call_wrapper(BS->FreePool, 1, mappings);
            return status;
        }
        changed_pages++;
    }

    Print(L"W^X page policy installed: %lu pages, %lu table splits\r\n",
          page_count, context.SplitCount);
    uefi_call_wrapper(BS->FreePool, 1, mappings);
    return EFI_SUCCESS;
}

EFI_STATUS EFIAPI efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *system_table) {
    EFI_LOADED_IMAGE *loaded_image = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *filesystem = NULL;
    EFI_FILE_HANDLE root = NULL;
    VOID *rng_protocol = NULL;
    FADAL_SERVICE_BINDING *http_binding = NULL;
    FADAL_DNS4_PROTOCOL *dns4_protocol = NULL;
    FADAL_SERVICE_BINDING *dns4_binding = NULL;
    EFI_STATUS status;
    VOID *payload = NULL;
    UINTN payload_size = 0;
    UINTN payload_memory_size = 0;
    UINT64 entry_offset = 0;
    UINTN service_index;
    FADAL_MEMORY_LAYOUT memory_layout;
    BOOLEAN has_memory_layout = FALSE;
    BOOLEAN dns4_lookup_succeeded = FALSE;
    FADAL_UEFI_ENTRY entry;
    EFI_GRAPHICS_OUTPUT_PROTOCOL *gop = NULL;
    FADAL_FRAMEBUFFER framebuffer;
    fadal_uefi_services services;

    InitializeLib(image, system_table);
    Print(L"Fadal UEFI loader\r\n");

    framebuffer.base = 0;
    framebuffer.width = 0;
    framebuffer.height = 0;
    framebuffer.pixels_per_scanline = 0;
    framebuffer.pixel_format = 0xffffffffU;
    status = uefi_call_wrapper(BS->LocateProtocol, 3,
                               &gEfiGraphicsOutputProtocolGuid, NULL,
                               (VOID **)&gop);
    if (!EFI_ERROR(status) && gop != NULL && gop->Mode != NULL &&
        gop->Mode->Info != NULL) {
        framebuffer.base = gop->Mode->FrameBufferBase;
        framebuffer.width = gop->Mode->Info->HorizontalResolution;
        framebuffer.height = gop->Mode->Info->VerticalResolution;
        framebuffer.pixels_per_scanline = gop->Mode->Info->PixelsPerScanLine;
        framebuffer.pixel_format = gop->Mode->Info->PixelFormat;
        Print(L"GOP framebuffer %ux%u\r\n", framebuffer.width, framebuffer.height);
    } else {
        Print(L"GOP framebuffer unavailable; text fallback\r\n");
    }

    status = uefi_call_wrapper(BS->HandleProtocol, 3, image,
                               &gEfiLoadedImageProtocolGuid,
                               (VOID **)&loaded_image);
    if (EFI_ERROR(status)) {
        Print(L"error: loaded-image protocol: %r\r\n", status);
        return status;
    }
    status = uefi_call_wrapper(BS->HandleProtocol, 3, loaded_image->DeviceHandle,
                               &gEfiSimpleFileSystemProtocolGuid,
                               (VOID **)&filesystem);
    if (EFI_ERROR(status)) {
        Print(L"error: filesystem protocol: %r\r\n", status);
        return status;
    }
    status = uefi_call_wrapper(filesystem->OpenVolume, 2, filesystem, &root);
    if (EFI_ERROR(status)) {
        Print(L"error: open ESP: %r\r\n", status);
        return status;
    }
    g_fadal_root = root;
    g_fadal_home = NULL;
    if (fadal_home_init() == FADAL_HOME_OK) {
        Print(L"persistent home ready: \\FADALHOME\r\n");
    } else {
        Print(L"persistent home unavailable; file commands disabled\r\n");
    }
    g_fadal_snp_interface_count =
        fadal_protocol_handle_count(&gFadalSimpleNetworkGuid);
    Print(L"UEFI network audit: SNP interfaces=%lu\r\n",
          g_fadal_snp_interface_count);
    g_fadal_ip4_config2 = NULL;
    status = uefi_call_wrapper(BS->LocateProtocol, 3, &gFadalIp4Config2Guid, NULL,
                               (VOID **)&g_fadal_ip4_config2);
    Print(L"UEFI network audit: EFI_IP4_CONFIG2 handles=%lu LocateProtocol status=%r\r\n",
          fadal_protocol_handle_count(&gFadalIp4Config2Guid), status);
    if (EFI_ERROR(status)) g_fadal_ip4_config2 = NULL;
    status = uefi_call_wrapper(BS->LocateProtocol, 3, &gFadalRngProtocolGuid, NULL,
                               &rng_protocol);
    Print(L"UEFI network audit: EFI_RNG protocol=%s\r\n",
          !EFI_ERROR(status) && rng_protocol != NULL ? L"available" : L"unavailable");
    status = uefi_call_wrapper(BS->LocateProtocol, 3, &gFadalDns4BindingGuid, NULL,
                               &dns4_binding);
    if (EFI_ERROR(status)) dns4_binding = NULL;
    Print(L"UEFI network audit: DNS4 service binding=%s handles=%lu\r\n",
          dns4_binding != NULL ? L"available" : L"unavailable",
          fadal_protocol_handle_count(&gFadalDns4BindingGuid));
    status = uefi_call_wrapper(BS->LocateProtocol, 3, &gFadalDns4ProtocolGuid, NULL,
                               (VOID **)&dns4_protocol);
    Print(L"UEFI network audit: EFI_DNS4 protocol=%s status=%r\r\n",
          !EFI_ERROR(status) && dns4_protocol != NULL ? L"available" : L"unavailable",
          status);
    services.dns4_binding_available = dns4_binding != NULL;
    services.dns4_protocol_available = !EFI_ERROR(status) && dns4_protocol != NULL;
    g_fadal_dns4 = dns4_protocol;
    g_fadal_dns4_child = NULL;
    if (g_fadal_dns4 == NULL && dns4_binding != NULL) {
        status = fadal_dns4_probe(dns4_binding, image, &dns4_lookup_succeeded);
    } else if (g_fadal_dns4 != NULL) {
        status = fadal_dns4_probe(NULL, image, &dns4_lookup_succeeded);
    } else {
        status = EFI_NOT_FOUND;
    }
    Print(L"UEFI network audit: EFI_DNS4 instance=%s lookup=%s\r\n",
          g_fadal_dns4 != NULL ? L"available" : L"unavailable",
          dns4_lookup_succeeded ? L"passed" : L"unverified");
    if (g_fadal_dns4 != NULL && !EFI_ERROR(status)) {
        Print(L"UEFI network audit: EFI_DNS4 bounded HostNameToIp resolver ready\r\n");
    }
    services.dns4_protocol_available = g_fadal_dns4 != NULL;
    g_fadal_http = NULL;
    g_fadal_http_child = NULL;
    g_fadal_http_binding_available = FALSE;
    status = uefi_call_wrapper(BS->LocateProtocol, 3, &gFadalHttpProtocolGuid, NULL,
                               (VOID **)&g_fadal_http);
    Print(L"UEFI network audit: EFI_HTTP LocateProtocol status=%r\r\n", status);
    if (EFI_ERROR(status)) g_fadal_http = NULL;
    status = uefi_call_wrapper(BS->LocateProtocol, 3, &gFadalHttpBindingGuid, NULL,
                               (VOID **)&http_binding);
    if (EFI_ERROR(status)) http_binding = NULL;
    g_fadal_http_binding_available = http_binding != NULL;
    Print(L"UEFI network audit: HTTP service binding=%s\r\n",
          g_fadal_http_binding_available ? L"available" : L"unavailable");
    if (g_fadal_http == NULL && http_binding != NULL) {
        status = uefi_call_wrapper(http_binding->CreateChild, 2, http_binding,
                                   &g_fadal_http_child);
        Print(L"UEFI network audit: EFI_HTTP CreateChild status=%r\r\n", status);
        if (!EFI_ERROR(status)) {
            status = uefi_call_wrapper(BS->OpenProtocol, 6, g_fadal_http_child,
                                       &gFadalHttpProtocolGuid, (VOID **)&g_fadal_http,
                                       image, NULL, EFI_OPEN_PROTOCOL_GET_PROTOCOL);
            Print(L"UEFI network audit: EFI_HTTP OpenProtocol status=%r\r\n", status);
            if (EFI_ERROR(status)) g_fadal_http = NULL;
        }
    }
    Print(L"UEFI network audit: EFI_HTTP protocol=%s; hostname lookup delegated to EFI_HTTP when available\r\n",
          g_fadal_http != NULL ? L"available" : L"unavailable");
    if (g_fadal_http == NULL) {
        g_fadal_http = NULL;
        Print(L"HTTP service unavailable; desktop downloads disabled\r\n");
    } else {
        Print(L"UEFI HTTP service available; desktop downloads enabled\r\n");
    }

    status = read_payload(root, &payload, &payload_size, &payload_memory_size,
                          &entry_offset, &memory_layout, &has_memory_layout);
    if (EFI_ERROR(status)) {
        Print(L"error: FADAL.KRN is not a supported Fadal64 payload: %r\r\n", status);
        return status;
    }

    Print(L"payload loaded (%lu file / %lu memory bytes)\r\n",
          payload_size, payload_memory_size);
    if (has_memory_layout) {
        status = protect_payload_pages(payload, payload_memory_size,
                                       &memory_layout);
        if (EFI_ERROR(status)) {
            UINTN pages = (payload_memory_size + FADAL_PAGE_SIZE - 1U) /
                          FADAL_PAGE_SIZE;
            Print(L"error: refusing unprotected FDL64 v3 payload: %r\r\n", status);
            uefi_call_wrapper(BS->FreePages, 2,
                              (EFI_PHYSICAL_ADDRESS)(UINTN)payload, pages);
            return status;
        }
    } else {
        Print(L"warning: legacy FDL64 v2 has no W^X segment manifest\r\n");
    }
    services.http_download = fadal_http_download;
    services.http_available = g_fadal_http != NULL;
    services.home_list = fadal_home_list;
    services.home_read = fadal_home_read;
    services.home_write = fadal_home_write;
    services.home_available = g_fadal_home != NULL;
    services.home_delete = fadal_home_delete;
    services.home_is_directory = fadal_home_is_directory;
    services.home_mkdir = fadal_home_mkdir;
    services.simple_network_available = g_fadal_snp_interface_count != 0;
    services.http_binding_available = g_fadal_http_binding_available;
    services.snp_interface_count = (fadal_net_u32)g_fadal_snp_interface_count;
    services.ipv4_configured = g_fadal_ipv4_configured ? 1U : 0U;
    services.ipv4_route_count = (fadal_net_u32)g_fadal_ipv4_route_count;
    services.http_request_count = (fadal_net_u32)g_fadal_http_request_count;
    services.http_success_count = (fadal_net_u32)g_fadal_http_success_count;
    for (service_index = 0; service_index < 4; service_index++) {
        services.ipv4_address[service_index] = g_fadal_ipv4_station[service_index];
        services.ipv4_subnet_mask[service_index] = g_fadal_ipv4_subnet_mask[service_index];
    }
    g_fadal_services = &services;
    entry = (FADAL_UEFI_ENTRY)((UINT8 *)payload + entry_offset);
    entry(&framebuffer, &services);
    return EFI_SUCCESS;
}
