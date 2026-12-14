#include <jni.h>
#include <string>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <libusb-1.0/libusb.h>
#include <libimobiledevice/libimobiledevice.h>
#include <libimobiledevice/lockdown.h>
#include <plist/plist.h>

std::string get_plist_string(lockdownd_client_t client, const char* domain, const char* key) {
    plist_t node = nullptr;
    if (lockdownd_get_value(client, domain, key, &node) == LOCKDOWN_E_SUCCESS && node != nullptr) {
        char* str_val = nullptr;
        uint64_t uint_val = 0;
        uint8_t bool_val = 0;
        std::string result = "N/A";

        plist_type type = plist_get_node_type(node);
        if (type == PLIST_STRING) {
            plist_get_string_val(node, &str_val);
            if (str_val) {
                result = std::string(str_val);
                free(str_val);
            }
        } else if (type == PLIST_UINT) {
            plist_get_uint_val(node, &uint_val);
            result = std::to_string(uint_val);
        } else if (type == PLIST_BOOLEAN) {
            plist_get_bool_val(node, &bool_val);
            result = bool_val ? "Ya" : "Tidak";
        }
        plist_free(node);
        return result;
    }
    return "Perlu Trust / Tidak Tersedia";
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_checker_ios_MainActivity_readIosInfoFromFd(
        JNIEnv* env,
        jobject /* this */,
        jint fileDescriptor) {

    std::stringstream report;
    libusb_context* ctx = nullptr;
    libusb_device_handle* devh = nullptr;

    libusb_set_option(nullptr, LIBUSB_OPTION_NO_DEVICE_DISCOVERY, nullptr);

    if (libusb_init(&ctx) < 0) {
        return env->NewStringUTF("Gagal inisialisasi libusb.");
    }

    if (libusb_wrap_sys_device(ctx, (intptr_t)fileDescriptor, &devh) < 0) {
        libusb_exit(ctx);
        return env->NewStringUTF("Gagal membaca File Descriptor USB Android.");
    }

    libusb_device* dev = libusb_get_device(devh);
    struct libusb_device_descriptor desc;
    libusb_get_device_descriptor(dev, &desc);

    char serial[256] = {0};
    if (desc.iSerialNumber > 0) {
        libusb_get_string_descriptor_ascii(devh, desc.iSerialNumber, (unsigned char*)serial, sizeof(serial));
    }

    report << "=== KONEKSI USB TERDETEKSI ===\n";
    report << "Vendor ID: 0x" << std::hex << desc.idVendor << " | Product ID: 0x" << desc.idProduct << std::dec << "\n";
    report << "USB Serial/UDID: " << (strlen(serial) > 0 ? serial : "Tidak terbaca") << "\n\n";

    idevice_t device = nullptr;
    lockdownd_client_t lockdown = nullptr;

    if (strlen(serial) > 0 && idevice_new(&device, serial) == IDEVICE_E_SUCCESS) {
        if (lockdownd_client_new_with_handshake(device, &lockdown, "iOSCheckerAndroid") == LOCKDOWN_E_SUCCESS) {
            report NewStringUTF(report.str().c_str());
}
