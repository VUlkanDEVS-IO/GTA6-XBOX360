#include <stdbool.h>
#include <stdint.h>

#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"

enum {
    SPLASH_MS = 1500,
    BUFFERS = 2,
    SWAP_INTERVAL = 1,
    BEGIN_TIMEOUT_MS = 5000,
    CLEAR_ARGB = 0xFF182840,
};

static uint32_t colour_from_controller(const INPUT_GAMEPAD *pad)
{
    const uint32_t dim = 255u - pad->left_trigger;
    const uint32_t red = (uint32_t)(pad->thumb_lx + 32768) >> 8;
    const uint32_t green = (uint32_t)(pad->thumb_ry + 32768) >> 8;
    const uint32_t blue = pad->right_trigger;

    return 0xFF000000u
        | ((red * dim / 255u) << 16)
        | ((green * dim / 255u) << 8)
        | (blue * dim / 255u);
}

int main(void)
{
    xsdk_log_write("GTA6 research: Xbox 360 XEX bring-up");
    xsdk_log_write("This is a hardware test, not GTA VI gameplay.");

    NTSTATUS status = xsdk_splash_show(SPLASH_MS);
    if (!NT_SUCCESS(status))
        xsdk_log_write("splash warning: 0x%08X", (unsigned)status);

    status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("FAIL: xsdk_gpu_open 0x%08X", (unsigned)status);
        return 1;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, BUFFERS, SWAP_INTERVAL, &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("FAIL: xsdk_present_open 0x%08X", (unsigned)status);
        (void)xsdk_gpu_close();
        return 1;
    }

    xsdk_log_write("PASS: display initialized at %ux%u", (unsigned)width, (unsigned)height);
    xsdk_log_write("Move sticks/triggers to change colour; press Back to exit.");

    uint32_t frame = 0;
    for (;;) {
        INPUT_STATE input = { 0 };
        const uint32_t input_status = XamInputGetState(0, 0, &input);
        if (input_status != ERROR_SUCCESS) {
            input = (INPUT_STATE){ 0 };
            if (frame == 0)
                xsdk_log_write("WARN: controller not detected (0x%08X)", (unsigned)input_status);
        }

        if (input.gamepad.buttons & INPUT_GAMEPAD_BACK)
            break;

        uint32_t address = 0;
        status = xsdk_present_begin(&address, BEGIN_TIMEOUT_MS);
        if (!NT_SUCCESS(status)) {
            xsdk_log_write("FAIL: present_begin 0x%08X", (unsigned)status);
            break;
        }

        const uint32_t colour = input_status == ERROR_SUCCESS
            ? colour_from_controller(&input.gamepad) : CLEAR_ARGB;
        xsdk_gpu_resolve(address, width, height, colour);
        xsdk_present_end();
        ++frame;
    }

    xsdk_present_close();
    status = xsdk_gpu_close();
    if (!NT_SUCCESS(status))
        xsdk_log_write("WARN: gpu_close 0x%08X", (unsigned)status);

    xsdk_log_write("PASS: title exited cleanly after %u frames", (unsigned)frame);
    return 0;
}
