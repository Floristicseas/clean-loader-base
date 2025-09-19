#include "ui.hh"
#include "../globals.hh"
#include "../imgui/imgui.h"
#include "../imgui/imgui_internal.h"
#include <thread>
#include <string>

std::string key_input = "";

bool IsInternetConnected() {
    int result = system("ping -c 1 google.com");
    return result == 0;
}

void TextCentered(std::string text) {
    ImVec2 windowSize = ImGui::GetWindowSize();
    ImVec2 textSize = ImGui::CalcTextSize(text.c_str());

    float horizontalIndentation = (windowSize.x - textSize.x) * 0.5f;
    float verticalIndentation = (windowSize.y - textSize.y) * 0.5f;

    float minHorizontalIndentation = 20.0f;
    if (horizontalIndentation <= minHorizontalIndentation)
        horizontalIndentation = minHorizontalIndentation;

    float minVerticalIndentation = 20.0f;
    if (verticalIndentation <= minVerticalIndentation)
        verticalIndentation = minVerticalIndentation;

    ImGui::SetCursorPosX(horizontalIndentation);
    ImGui::SetCursorPosY(verticalIndentation);

    ImGui::PushTextWrapPos(windowSize.x - horizontalIndentation);
    ImGui::TextWrapped(text.c_str());
    ImGui::PopTextWrapPos();
}

void ui::render() {
    if (!globals.active) return;

    ImGui::SetNextWindowPos(ImVec2(window_pos.x, window_pos.y), ImGuiCond_Once);
    ImGui::SetNextWindowSize(ImVec2(window_size.x, window_size.y));
    ImGui::SetNextWindowBgAlpha(1.0f);

    ImGui::Begin(window_title, &globals.active, window_flags);
    {
        ImGuiStyle& style = ImGui::GetStyle();

        if (!globals.checked_connection) {
            if (IsInternetConnected()) {
                globals.connection_message = ("Connected");
            }
            else {
                globals.connection_message = ("Failed to check connection!");
                globals.fail_message = "Failed to check connection!";
                globals.failed = true;
            }
            globals.checked_connection = true;
        }

        if (globals.failed) {
            TextCentered(globals.fail_message.c_str());
            globals.tick_count++;
            if (globals.tick_count > 500)
                exit(1337);
        }

        if (globals.login_form && !globals.failed) {
            ImGui::SetCursorPos(ImVec2(60, 110));
            ImGui::InputText("", globals.key, IM_ARRAYSIZE(globals.key));
            key_input = globals.key;

            ImGui::SetCursorPos(ImVec2(60, 150));
            if (ImGui::Button("Login", ImVec2(260, 20))) {
                if (key_input == "key") {
                    globals.login_form = false;
                    globals.login_loading = true;
                }
                else if (key_input == "hwid") {
                    globals.fail_message = "Invalid HWID. Please contact support.";
                    globals.failed = true;
                }
                else {
                    globals.fail_message = "Wrong key";
                    globals.failed = true;
                }
            }
        }
        else if (globals.login_loading && !globals.failed) {
            static float progress = 0.0f, progress_dir = 1.0f, limitter = 1.0f;
            if (progress < limitter)
                progress += progress_dir * 0.5f * ImGui::GetIO().DeltaTime;
            else {
                globals.main_form = true;
                globals.login_loading = false;
            }
            ImGui::SetCursorPos(ImVec2(7, 130));
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
            ImGui::ProgressBar(progress, ImVec2(385.0f, 20.0f));
        }
        else if (globals.main_form && !globals.failed) {
            auto p = ImGui::GetWindowPos();
            ImGuiContext& g = *GImGui;
            ImFont* font = g.Font;

            window_title = "example";

            // Updated product list
            const char* items[] = {
                "Skeet",
                "Fatality",
                "Primordial",
                "Onetap",
                "Airflow",
                "Nemesis",
                "Havoc"
            };
            static int item_current = 0;
            ImGui::SetCursorPos(ImVec2(15, 50));
            ImGui::ListBox("", &item_current, items, IM_ARRAYSIZE(items), 7);
            ImGui::GetWindowDrawList()->AddRect(ImVec2(p.x + 15, p.y + 50), ImVec2(p.x + 185, p.y + 145), ImColor(97, 173, 255, 25), 0);

            // Load tab
            ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p.x + 200, p.y + 50), ImVec2(p.x + 385, p.y + 145), ImColor(19, 19, 19, 255), 0);
            ImGui::GetWindowDrawList()->AddRect(ImVec2(p.x + 200, p.y + 50), ImVec2(p.x + 385, p.y + 145), ImColor(97, 173, 255, 25), 0);
            std::string current_product = items[item_current];
            ImGui::SetCursorPos(ImVec2(210, 60));
            ImGui::Text(current_product.c_str());
            ImGui::SetCursorPos(ImVec2(210, 80));
            if (ImGui::Button("Load", ImVec2(165, 20))) {
                globals.final_selected_product = item_current;
                globals.loading_product = true;
                globals.main_form = false;
            }
            ImGui::SetCursorPos(ImVec2(210, 110));
            if (ImGui::Button("Exit", ImVec2(165, 20))) {
                exit(0);
            }

            // Information tab
            ImGui::SetCursorPos(ImVec2(15, 160));
            ImGui::Text("");
            ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p.x + 15, p.y + 35 + 35 + 180 + 30), ImVec2(p.x + 385, p.y + 180), ImColor(19, 19, 19, 255), 0);
            ImGui::GetWindowDrawList()->AddRect(ImVec2(p.x + 15, p.y + 35 + 35 + 180 + 30), ImVec2(p.x + 385, p.y + 180), ImColor(97, 173, 255, 25), 0);
            ImGui::SetCursorPos(ImVec2(25, 190));
            ImGui::Text("Status: ");
            int status_width = ImGui::CalcTextSize("Status: ").x;
            ImColor status_color;

            // Product info
            switch (item_current) {
            case 0: globals.status = "Undetected"; globals.last_uptade = "1 month ago"; globals.version = "3.3.0"; globals.connection_message = "30 days"; status_color = ImColor(89, 255, 0, 255); break;
            case 1: globals.status = "Undetected"; globals.last_uptade = "2 weeks ago"; globals.version = "1.5.2"; globals.connection_message = "15 days"; status_color = ImColor(89, 255, 0, 255); break;
            case 2: globals.status = "Undetected"; globals.last_uptade = "1 week ago"; globals.version = "2.0.0"; globals.connection_message = "20 days"; status_color = ImColor(89, 255, 0, 255); break;
            case 3: globals.status = "Undetected"; globals.last_uptade = "5 days ago"; globals.version = "4.4.4"; globals.connection_message = "10 days"; status_color = ImColor(89, 255, 0, 255); break;
            case 4: globals.status = "Undetected"; globals.last_uptade = "3 days ago"; globals.version = "1.2.1"; globals.connection_message = "25 days"; status_color = ImColor(89, 255, 0, 255); break;
            case 5: globals.status = "Undetected"; globals.last_uptade = "2 days ago"; globals.version = "5.0.1"; globals.connection_message = "40 days"; status_color = ImColor(89, 255, 0, 255); break;
            case 6: globals.status = "Undetected"; globals.last_uptade = "Today"; globals.version = "6.6.6"; globals.connection_message = "50 days"; status_color = ImColor(89, 255, 0, 255); break;
            default: globals.status = "unknown"; globals.last_uptade = "unknown"; globals.version = "unknown"; globals.connection_message = "unknown"; status_color = ImColor(252, 186, 3, 255); break;
            }

            ImGui::GetWindowDrawList()->AddText(font, 13, ImVec2(p.x + 25 + status_width, p.y + 190), status_color, globals.status.c_str());
            ImGui::SetCursorPos(ImVec2(25, 210));
            ImGui::Text("Updated: ");
            int last_update_width = ImGui::CalcTextSize("Updated: ").x;
            ImGui::GetWindowDrawList()->AddText(font, 13, ImVec2(p.x + 25 + last_update_width, p.y + 210), ImColor(99, 182, 255, 255), globals.last_uptade.c_str());
            ImGui::SetCursorPos(ImVec2(25, 230));
            ImGui::Text("Version: ");
            int version_width = ImGui::CalcTextSize("Version: ").x;
            ImGui::GetWindowDrawList()->AddText(font, 13, ImVec2(p.x + 25 + version_width, p.y + 230), ImColor(99, 182, 255, 255), globals.version.c_str());
            ImGui::SetCursorPos(ImVec2(25, 250));
            ImGui::Text("Expire: ");
            int connection_width = ImGui::CalcTextSize("Expire: ").x;
            ImGui::GetWindowDrawList()->AddText(font, 13, ImVec2(p.x + 25 + connection_width, p.y + 250), ImColor(89, 255, 0, 255), globals.connection_message.c_str());
        }
        else if (globals.loading_product && !globals.failed) {
            static float progress = 0.0f, progress_dir = 1.0f, limitter = 1.0f;

            const char* loading_messages[] = {
                "Requesting to auth...",
                "Loading kernels...",
                "Initializing modules...",
                "Finalizing setup...",
                "Almost done!"
            };

            int message_index = static_cast<int>((progress / limitter) * (sizeof(loading_messages) / sizeof(loading_messages[0])));
            if (message_index >= (int)(sizeof(loading_messages) / sizeof(loading_messages[0])))
                message_index = (sizeof(loading_messages) / sizeof(loading_messages[0])) - 1;

            if (progress < limitter) {
                ImGui::SetCursorPos(ImVec2(7, 130));
                style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
                TextCentered(loading_messages[message_index]);
                progress += progress_dir * 0.1f * ImGui::GetIO().DeltaTime; // No maintenance check
            }
            else {
                globals.loaded_product = true;
                TextCentered("Loaded!");
                globals.tick_count++;
                if (globals.tick_count > 500)
                    exit(1337);
            }
        }
    }
    ImGui::End();
}

void ui::init(LPDIRECT3DDEVICE9 device) {
    dev = device;
    ImGui::StyleColorsDark();
    ImVec4* colors = ImGui::GetStyle().Colors;
    colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
}
