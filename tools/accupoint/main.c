#include <ApplicationServices/ApplicationServices.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/hid/IOHIDDevice.h>
#include <stdint.h>

static unsigned held;

static void emit(CGEventType type, CGPoint point, CGMouseButton button) {
    CGEventRef event = CGEventCreateMouseEvent(NULL, type, point, button);
    if (event) {
        CGEventPost(kCGSessionEventTap, event);
        CFRelease(event);
    }
}

static void report(void *context, IOReturn status, void *sender,
                   IOHIDReportType type, uint32_t id, uint8_t *bytes, CFIndex size) {
    if (status || id != 24 || size != 4 || bytes[0] != 24) return;
    unsigned buttons = bytes[1] & 3;
    CGEventRef cursor = CGEventCreate(NULL);
    if (!cursor) return;
    CGPoint point = CGEventGetLocation(cursor);
    CFRelease(cursor);
    if ((held ^ buttons) & 1)
        emit(buttons & 1 ? kCGEventLeftMouseDown : kCGEventLeftMouseUp, point, kCGMouseButtonLeft);
    if ((held ^ buttons) & 2)
        emit(buttons & 2 ? kCGEventRightMouseDown : kCGEventRightMouseUp, point, kCGMouseButtonRight);
    held = buttons;
    int dx = (int8_t)bytes[2], dy = (int8_t)bytes[3];
    if (dx || dy) {
        point.x += dx;
        point.y += dy;
        CGEventType kind = held & 1 ? kCGEventLeftMouseDragged :
                           held & 2 ? kCGEventRightMouseDragged : kCGEventMouseMoved;
        emit(kind, point, held & 2 && !(held & 1) ? kCGMouseButtonRight : kCGMouseButtonLeft);
    }
}

int main(void) {
    bool listen = CGPreflightListenEventAccess() || CGRequestListenEventAccess();
    bool post = CGPreflightPostEventAccess() || CGRequestPostEventAccess();
    if (!listen || !post) return 2;
    io_service_t service = IOServiceGetMatchingService(kIOMainPortDefault,
                                                      IOServiceMatching("VoodooI2CHIDDevice"));
    if (!service) return 3;
    IOHIDDeviceRef device = IOHIDDeviceCreate(NULL, service);
    IOObjectRelease(service);
    if (!device || IOHIDDeviceOpen(device, kIOHIDOptionsTypeNone) != kIOReturnSuccess) return 4;
    CFTypeRef vendor = IOHIDDeviceGetProperty(device, CFSTR("VendorID"));
    CFTypeRef product = IOHIDDeviceGetProperty(device, CFSTR("ProductID"));
    int v = 0, p = 0;
    if (!vendor || !product || CFGetTypeID(vendor) != CFNumberGetTypeID() ||
        CFGetTypeID(product) != CFNumberGetTypeID() ||
        !CFNumberGetValue(vendor, kCFNumberIntType, &v) ||
        !CFNumberGetValue(product, kCFNumberIntType, &p) || v != 0x06cb || p != 0xcddc) return 5;
    static uint8_t buffer[256];
    IOHIDDeviceRegisterInputReportCallback(device, buffer, sizeof(buffer), report, NULL);
    IOHIDDeviceScheduleWithRunLoop(device, CFRunLoopGetCurrent(), kCFRunLoopDefaultMode);
    CFRunLoopRun();
    return 0;
}
