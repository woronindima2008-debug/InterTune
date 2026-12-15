#include <nfsmw_sdk/nfsmw_sdk.h>
#include <nfsmw_sdk/input.h>
#include <nfsmw_sdk/hotkeys.h>

#include <atomic>
#include <cstdint>

NFSMW_PLUGIN_DECLARE("FreezeRacers", "1.0.0", "Dmitry Translation")

namespace {
    // The hotkey helper polls on its own thread. It only posts a request;
    // all game-object access below happens in the game's input-poll callback.
    std::atomic<bool> g_toggleRequested{false};
    bool g_frozen = false;

    constexpr std::uintptr_t kVehicleListData = 0x0092CD1C;
    constexpr std::uintptr_t kVehicleListCount = 0x0092CD24;

    // Retail MW 2005 v1.3 IVehicle MSVC vtable slots.
    constexpr std::size_t kGetDriverClassSlot = 22;
    constexpr std::size_t kForceStopOnSlot = 28;
    constexpr std::size_t kForceStopOffSlot = 29;

    // DriverClass::Racer; ForceStopType::ForceStop.
    constexpr int kRacerDriverClass = 3;
    constexpr int kForceStop = 1;

    using GetDriverClassFn = int(NFSMW_THISCALL*)(void*);
    using ForceStopFn = void(NFSMW_THISCALL*)(void*, int);

    void apply_freeze_state() {
        const auto count = *reinterpret_cast<const std::uint32_t*>(kVehicleListCount);
        auto** vehicles = *reinterpret_cast<void***>(kVehicleListData);

        if (!vehicles || count > 64) return;

        for (std::uint32_t i = 0; i < count; ++i) {
            void* vehicle = vehicles[i];
            if (!vehicle) continue;

            auto** vtable = *reinterpret_cast<void***>(vehicle);
            if (!vtable) continue;

            const auto getDriverClass =
                reinterpret_cast<GetDriverClassFn>(vtable[kGetDriverClassSlot]);
            if (!getDriverClass || getDriverClass(vehicle) != kRacerDriverClass)
                continue;

            const auto forceStop =
                reinterpret_cast<ForceStopFn>(
                    vtable[g_frozen ? kForceStopOnSlot : kForceStopOffSlot]);
            if (forceStop) forceStop(vehicle, kForceStop);
        }
    }
}

NFSMW_PLUGIN_MAIN() {
    nfsmw_hotkey_register('X', [](void*) {
        g_toggleRequested.store(true, std::memory_order_release);
    }, nullptr);
    nfsmw_hotkeys_start();

    const bool hookInstalled = nfsmw::input::on_poll([]() {
        const bool toggled =
            g_toggleRequested.exchange(false, std::memory_order_acq_rel);
        if (toggled) {
            g_frozen = !g_frozen;
            OutputDebugStringA(g_frozen
                ? "[FreezeRacers] Opponents frozen\n"
                : "[FreezeRacers] Opponents resumed\n");
            apply_freeze_state();
        } else if (g_frozen) {
            // Re-apply while enabled so racers spawned after the toggle are
            // frozen too. Only DriverClass::Racer is affected.
            apply_freeze_state();
        }
    });

    if (!hookInstalled) {
        OutputDebugStringA("[FreezeRacers] ERROR: input-poll hook failed\n");
        return NFSMW_FAIL;
    }

    OutputDebugStringA("[FreezeRacers] Loaded. Press X to toggle.\n");
    return NFSMW_OK;
}
