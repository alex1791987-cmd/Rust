#include <include.h>
#include <sdk/enums.h>

int main() {
    printf("starting project\n");

    if (!m.attach(L"RustClient.exe")) {
        printf("failed to attach to rust\n");
        return -1;
    }

    globals->game_assembly = m.get_module_base(L"GameAssembly.dll");

    if (!overlay::initialize(L"UnityWndClass", L"Rust")) {
        printf("failed to setup overlay\n");
        return -1;
    }

    printf("setup everything\n");
    printf("game assembly -> 0x%llx\n", globals->game_assembly);

    MSG msg = { 0 };
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            continue;
        }

        if (!overlay::scale())
            break;

        if (GetKeyState(VK_END))
            break;

        auto shown = GetKeyState(VK_INSERT);
        overlay::click_through(!shown);

        window::new_frame();

        camera->update();

        ImGui::GetForegroundDrawList()->AddText(
            ImVec2(50, 50),
            ImColor(255, 255, 255),
            std::string(std::to_string(ImGui::GetIO().Framerate)).c_str()
        );

        static uint64_t active_item_object = 0;

        uint64_t object_local = m.read<uint64_t>(base_networkable->object_dictionary_array + 0x20 + (0 * 0x8));
        if (object_local) {

            printf("object_local = 0x%llx", object_local);

            //free cam

            int playerFlags = m.read<int>(object_local + offsets::BasePlayer::playerFlags);
            printf("playerFlags before modification: 0x%X", playerFlags);
            {
                static bool was_admin_flags_enabled = false;
                int flags = m.read<int>(object_local + offsets::BasePlayer::playerFlags);
                bool is_admin = flags & (int)enums::PlayerFlags::IsAdmin;

                if (config->admin_flags_enabled && !is_admin)
                {
                    m.write<int>(object_local + offsets::BasePlayer::playerFlags, flags | (int)enums::PlayerFlags::IsAdmin);
                }
                else if (!config->admin_flags_enabled && was_admin_flags_enabled && is_admin)
                {
                    m.write<int>(object_local + offsets::BasePlayer::playerFlags, flags & ~(int)enums::PlayerFlags::IsAdmin);
                }
                was_admin_flags_enabled = config->admin_flags_enabled;
            }

            // speed hacks

            if (config->speed_modifier_enabled && GetAsyncKeyState(config->speed_modifier_key)) {
                m.write<float>(object_local + offsets::BasePlayer::weaponMoveSpeedScale, 2);
            }
            else {
                m.write<float>(object_local + offsets::BasePlayer::weaponMoveSpeedScale, 1);
            }

            // decrypts
            uint64_t active_item = decryption::decrypt_cl_active_item(
                m.read<uint64_t>(object_local + offsets::BasePlayer::clActiveItem)
            );

            uint64_t object_inventory = decryption::decrypt_player_inventory(
                m.read<uint64_t>(object_local + offsets::BasePlayer::inventoryValue)
            );


            // checks what item your holding 
            if (object_inventory && active_item) {
                uint64_t inventory_belt = m.read<uint64_t>(object_inventory + offsets::PlayerInventory::invBelt);
                uint64_t belt_list = m.read<uint64_t>(inventory_belt + offsets::ItemContainer::itemList);

                uint64_t belt_array = m.read<uint64_t>(belt_list + 0x10);
                for (int idx = 0; idx < 6; idx++) {
                    uint64_t current_item = m.read<uint64_t>(belt_array + 0x20 + (idx * 0x8));
                    if (!current_item)
                        continue;

                    uint64_t item_uid = m.read<uint64_t>(current_item + offsets::Item::uid);
                    if (item_uid == active_item) {
                        active_item_object = current_item;
                    }
                }

                // these 2 togetrher, create absolute zero reocil
                if (active_item_object) {
                    uint64_t gobject = m.read<uint64_t>(active_item_object + offsets::Item::object);
                    if (config->recoil_control_enabled) {
                        uint64_t recoil_properties = m.read<uint64_t>(gobject + offsets::BaseProjectile::recoil);
                        uint64_t recoil_override = m.read<uint64_t>(recoil_properties + offsets::RecoilProperties::newRecoilOverride);
                        if (recoil_properties) {
                            m.write<float>(recoil_properties + offsets::RecoilProperties::recoilPitchMax, config->recoil_pitch);
                            m.write<float>(recoil_properties + offsets::RecoilProperties::recoilPitchMin, config->recoil_pitch);
                            m.write<float>(recoil_properties + offsets::RecoilProperties::recoilYawMax, config->recoil_yaw);
                            m.write<float>(recoil_properties + offsets::RecoilProperties::recoilYawMin, config->recoil_yaw);
                            m.write<float>(recoil_override + offsets::RecoilProperties::recoilPitchMax, config->recoil_pitch);
                            m.write<float>(recoil_override + offsets::RecoilProperties::recoilPitchMin, config->recoil_pitch);
                            m.write<float>(recoil_override + offsets::RecoilProperties::recoilYawMax, config->recoil_yaw);
                            m.write<float>(recoil_override + offsets::RecoilProperties::recoilYawMin, config->recoil_yaw);
                        }
                    }
                }
            }
        }


        //esp setup

        for (int i = 0; i < base_networkable->object_dictionary_size; i++) {
            uint64_t object = m.read<uint64_t>(base_networkable->object_dictionary_array + 0x20 + i * 0x8);
            if (!object)
                continue;

            if (i == 0)
                continue;

            uint64_t unk = m.read<uint64_t>(object + 0x0);
            unk = m.read<uint64_t>(unk + 0x10);

            static char buffer[128];
            if (!m.read(unk, buffer, sizeof(buffer))) {
                continue;
            }

            buffer[127] = '\0';
            uint64_t player_model = m.read<uint64_t>(object + offsets::BasePlayer::playerModel);
            if (!object_local)
                continue;

            Vector3 pos = m.read<Vector3>(player_model + offsets::BasePlayer::position);
            if (!pos.x)
                continue;

            int distance = static_cast<int>(camera->cam_pos.distance(pos));
            if (distance > config->esp_distance)
                continue;

            // is player sleeping?
            ImColor color = ImColor(0, 0, 0, 0);
            if (config->esp_enabled && strcmp(buffer, "BasePlayer") == 0) {
                uint64_t player_flags = m.read<uint64_t>(object + offsets::BasePlayer::playerFlags);
                bool is_sleeping = player_flags & static_cast<int>(enums::PlayerFlags::Sleeping);

                if (is_sleeping) {
                    if (config->sleeper_esp) {
                        color = ImColor(0, 0, 255);
                    }
                }
                else {
                    color = ImColor(255, 0, 0);
                }
            }
            else if (config->npc_esp && (strstr(buffer, "Scientist") || strstr(buffer, "TunnelDweller"))) {
                color = ImColor(255, 255, 0);
            }
            else if (config->corpse_esp && strcmp(buffer, "PlayerCorpse") == 0) {
                color = ImColor(128, 128, 128);
            }

            // where is enemys head? also allows world to screen to pos in reguards to head pos
            //start of actual esp

            if (color.Value.w > 0) {
                Vector3 head_pos = pos;
                head_pos.y += 1.8f;

                Vector2 screen_base = camera->WorldToScreen(pos);
                Vector2 screen_head = camera->WorldToScreen(head_pos);
                if (!screen_base.x || !screen_head.x)
                    continue;

                float height = screen_base.y - screen_head.y;
                float width = height * 0.5f;
                Vector2 top_left = { screen_head.x - width / 2, screen_head.y };
                Vector2 bottom_right = { screen_head.x + width / 2, screen_base.y };

                //box type
                if (config->esp_box_type == 0)
                {
                    ImGui::GetBackgroundDrawList()->AddRect({ top_left.x, top_left.y }, { bottom_right.x, bottom_right.y }, color, 0, 0, 1.0f);
                }
                //box esp, and its drawing of box around player
                else if (config->esp_box_type == 1)
                {
                    float corner_w = width / 4.f;
                    float corner_h = height / 5.f;

                    ImGui::GetBackgroundDrawList()->AddLine({ top_left.x, top_left.y }, { top_left.x + corner_w, top_left.y }, color, 1.0f);
                    ImGui::GetBackgroundDrawList()->AddLine({ top_left.x, top_left.y }, { top_left.x, top_left.y + corner_h }, color, 1.0f);

                    ImGui::GetBackgroundDrawList()->AddLine({ bottom_right.x - corner_w, top_left.y }, { bottom_right.x, top_left.y }, color, 1.0f);
                    ImGui::GetBackgroundDrawList()->AddLine({ bottom_right.x, top_left.y }, { bottom_right.x, top_left.y + corner_h }, color, 1.0f);

                    ImGui::GetBackgroundDrawList()->AddLine({ top_left.x, bottom_right.y - corner_h }, { top_left.x, bottom_right.y }, color, 1.0f);
                    ImGui::GetBackgroundDrawList()->AddLine({ top_left.x, bottom_right.y }, { top_left.x + corner_w, bottom_right.y }, color, 1.0f);

                    ImGui::GetBackgroundDrawList()->AddLine({ bottom_right.x - corner_w, bottom_right.y }, { bottom_right.x, bottom_right.y }, color, 1.0f);
                    ImGui::GetBackgroundDrawList()->AddLine({ bottom_right.x, bottom_right.y - corner_h }, { bottom_right.x, bottom_right.y }, color, 1.0f);
                }

                //name esp
                if (config->name_esp)
                {
                    uint64_t display_name_ptr = m.read<uint64_t>(object + offsets::BasePlayer::_displayName);
                    if (display_name_ptr)
                    {
                        int name_length = m.read<int>(display_name_ptr + 0x10);
                        if (name_length > 0 && name_length < 30)
                        {
                            wchar_t name_buffer_wide[32];
                            memset(name_buffer_wide, 0, sizeof(name_buffer_wide));
                            m.read(display_name_ptr + 0x14, name_buffer_wide, name_length * sizeof(wchar_t));

                            char name_buffer_mb[32];
                            memset(name_buffer_mb, 0, sizeof(name_buffer_mb));
                            wcstombs_s(nullptr, name_buffer_mb, sizeof(name_buffer_mb), name_buffer_wide, _TRUNCATE);

                            std::string player_name(name_buffer_mb);

                            if (!player_name.empty()) {
                                ImVec2 text_size = ImGui::CalcTextSize(player_name.c_str());
                                ImGui::GetBackgroundDrawList()->AddText({ top_left.x + (width - text_size.x) / 2, top_left.y - text_size.y - 2 }, ImColor(255, 255, 255), player_name.c_str());
                            }
                        }
                    }
                }

                //lines for esp, how far is the player? and it draws tracers
                std::string distance_text = std::to_string(distance) + "m";
                ImVec2 text_size = ImGui::CalcTextSize(distance_text.c_str());
                ImGui::GetBackgroundDrawList()->AddText({ screen_head.x - text_size.x / 2.f, screen_base.y + 2.f }, IM_COL32(255, 255, 255, 255), distance_text.c_str());

                if (config->snaplines_esp) {
                    ImGui::GetBackgroundDrawList()->AddLine({ ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y }, { screen_base.x, screen_base.y }, color, 1.0f);
                }
            }
        }


        if (shown) {
            ImGui::Begin("project");

            ImGui::End();
        }

        window::draw();
    }

    window::cleanup();
    m.detach();

    printf("peace\n");

    return 0;
}