#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Initialize stdio and wait for a USB serial connection, blinking the status
// LED (0.1 s on, 0.9 s off) while waiting.
// timeout_us: how long to wait; 0 = don't wait, -1 = wait forever.
// Returns true if connected, false on timeout.
extern bool stdiox_wait_usb(int32_t timeout_us);

// Same, but also polls abort_cb(abort_arg) while waiting (before each LED
// update, including the first). If it returns true, waiting stops and this
// returns false, same as a timeout. abort_cb may be NULL.
extern bool stdiox_wait_usb_cb(int32_t timeout_us,
                               bool (*abort_cb)(void *abort_arg),
                               void *abort_arg);

#ifdef __cplusplus
}; // extern "C"
#endif
