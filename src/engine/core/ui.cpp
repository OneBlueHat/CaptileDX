#include "ui.hpp"

#include <locale>
#include <sstream>
#include <string>
#include <vector>

#include "color.h"

ImFont* scoreDisplay = nullptr;
ImFont* scoreChangeDisplay = nullptr;

/*======== SCORE: SCORE =====================================================*/
Score::Score() {
    scoreDisp.color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    scoreDisp.text = "0";
    scoreChangeDisp.text = "";
}
/*===========================================================================*/

/*======== WITH_SEPARATORS ==================================================*/
std::string with_separators(long long value) {
    std::ostringstream out;
    out.imbue(std::locale(""));  // Name available on your system
    out << std::fixed << value;
    return out.str();
}
/*===========================================================================*/

/*======== SCORE: UPDATE ====================================================*/
void Score::update(int newScore, int newScoreChange, double currentTime) {
    displayUntil = currentTime + 3.0f;

    scoreDisp.text = with_separators(newScore);
    if (newScoreChange >= 0) {
        scoreChangeDisp.text = "+" + with_separators(newScoreChange);
        scoreChangeDisp.color = ImVec4(HEX2GLA(0x00FF00));  // TOML: colors/plusScore
    } else {
        scoreChangeDisp.text = with_separators(newScoreChange);
        scoreChangeDisp.color = ImVec4(HEX2GLA(0xFF0000));  // TOML: colors/minusScore
    }
}
/*===========================================================================*/

/*======== SCORE: DRAW ======================================================*/
void Score::draw(double timer) {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImDrawList* drawList = ImGui::GetForegroundDrawList();

    const float centerX = viewport->Pos.x + viewport->Size.x * 0.5f;
    const float topY = viewport->Pos.y + 8.0f;

    ImGui::PushFont(fonts.scoreDisplay);
    const float scoreFontSize = ImGui::GetFontSize();
    const ImVec2 scoreSize = ImGui::CalcTextSize(scoreDisp.text.c_str());
    ImGui::PopFont();

    drawList->AddText(
        fonts.scoreDisplay,
        scoreFontSize,
        ImVec2(centerX - scoreSize.x * 0.5f, topY),
        IM_COL32_WHITE,
        scoreDisp.text.c_str());

    if (timer <= displayUntil) {
        ImGui::PushFont(fonts.scoreChangeDisplay);
        const float changeFontSize = ImGui::GetFontSize();
        const ImVec2 changeSize =
            ImGui::CalcTextSize(scoreChangeDisp.text.c_str());
        ImGui::PopFont();

        drawList->AddText(
            fonts.scoreChangeDisplay,
            changeFontSize,
            ImVec2(centerX - changeSize.x * 0.5f, topY + scoreSize.y),
            ImGui::ColorConvertFloat4ToU32(scoreChangeDisp.color),
            scoreChangeDisp.text.c_str());
    }
}
/*===========================================================================*/
