#pragma once

#include <stdint.h>
#include <memory>

class _globals {
public:
    uint64_t game_assembly;
    uint64_t base_networkable;
    uint64_t base_camera;
    bool should_exit = false;
};

class _config {
public:
    // ESP
    bool esp_enabled = true;
    float esp_distance = 300.f;
    bool sleeper_esp = true;
    bool npc_esp = true;
    bool corpse_esp = true;
    bool name_esp = true;
    bool health_bar_esp = true;
    bool snaplines_esp = true;
    bool box_esp = true;
    int box_style = 0;
    bool health_esp = true;
    bool skeleton_esp = true;
    int esp_box_type = 0;

    // recoil
    bool recoil_control_enabled = true;
    float recoil_yaw = 0.0f;
    float recoil_pitch = 0.0f;

    // Misc
    bool admin_flags_enabled = false;
    bool fov_changer_enabled = false;
    float fov_value = 90.f;
    bool speed_modifier_enabled = false;
    int speed_modifier_key = 0;
    bool zoom_enabled = true;
    int zoom_key = VK_XBUTTON2; // or any key, like VK_RBUTTON
    float zoom_fov = 30.0f;

    // Aimbot
    bool aimbot_enabled = true;
    int aimbot_key = VK_RBUTTON; // Right mouse button
    float aimbot_fov = 90.f;
    float aimbot_smooth = 4.0f;

    // Chams
    bool hand_chams_enabled = true;
    bool weapon_chams_enabled = true;
    float hand_cham_color[4] = { 1.0f, 0.1f, 0.1f, 1.0f };   // Red hands
    float weapon_cham_color[4] = { 0.1f, 0.1f, 1.0f, 1.0f }; // Blue weapon
};

inline std::unique_ptr<_config> config = std::make_unique<_config>();
inline std::unique_ptr<_globals> globals = std::make_unique<_globals>();