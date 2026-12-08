#include "captilegameui.hpp"

#include <algorithm>
#include <cstdio>
#include <locale>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>

#include "events.h"
#include "color.h"
#include "imgui.h"
#include "ui.hpp"


namespace {
constexpr int kGridCols = 5;
constexpr int kGridRows = 5;
constexpr float kSpacing = 8.0f;            // Gap between buttons in pixels
constexpr float kMaxScreenFraction = 0.7f;  // Max portion of smaller screen axis used
}  // namespace

CaptileGameHUD::CaptileGameHUD() {
    for (int col = 0; col < kGridCols; ++col) {
        for (int row = 0; row < kGridRows; ++row) {
            Button& btn = tiles[col][row].button;
            char idBuf[32];
            std::snprintf(idBuf, sizeof(idBuf), "###tile_%d_%d", col, row);
            btn.id = idBuf;
            btn.label = "";
            btn.color = ImVec4(0.22f, 0.25f, 0.31f, 1.0f);
            btn.onClick = [col,row]{ eventQueue.enqueue(CLICK, std::make_shared<const EventClick>(col,row)); };
        }
    }
}

void CaptileGameHUD::draw(double currentTime, DrawArgs& args) {
    const ImGuiWindowFlags hudFlags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBringToFrontOnFocus;

    auto& gameArgs = static_cast<GameHUDArgs&>(args);

    const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    if (displaySize.x <= 0.0f || displaySize.y <= 0.0f) {
        return;
    }

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(displaySize);
    ImGui::Begin("##hud_overlay", nullptr, hudFlags);

    // Fit a square grid inside the smaller screen dimension
    const float maxGridExtent = std::min(displaySize.x, displaySize.y) * kMaxScreenFraction;
    const float totalSpacingX = kSpacing * static_cast<float>(kGridCols - 1);
    const float totalSpacingY = kSpacing * static_cast<float>(kGridRows - 1);
    const float tileSize = std::max(
        1.0f,
        std::min((maxGridExtent - totalSpacingX) / static_cast<float>(kGridCols),
                 (maxGridExtent - totalSpacingY) / static_cast<float>(kGridRows)));

    const float gridWidth = tileSize * static_cast<float>(kGridCols) + totalSpacingX;
    const float gridHeight = tileSize * static_cast<float>(kGridRows) + totalSpacingY;

    // Top-left origin so the entire 5x5 grid is centered on screen
    const float originX = (displaySize.x - gridWidth) * 0.5f;
    const float originY = (displaySize.y - gridHeight) * 0.5f;

    for (int col = 0; col < kGridCols; ++col) {
        for (int row = 0; row < kGridRows; ++row) {
            Button& btn = tiles[col][row].button;

            btn.size = ImVec2(tileSize, tileSize);
            btn.position = ImVec2(
                originX + static_cast<float>(col) * (tileSize + kSpacing),
                originY + static_cast<float>(row) * (tileSize + kSpacing));

            ImGui::SetCursorScreenPos(btn.position);
            ImGui::PushStyleColor(ImGuiCol_Button, btn.color);

            // Combine visible label and unique ImGui ID (##...)
            const std::string buttonText = btn.label + btn.id;
            if (ImGui::Button(buttonText.c_str(), btn.size)) {
                if (btn.onClick) {
                    btn.onClick();
                }
            }

            

            ImGui::PopStyleColor();
        }
    }

    score.draw(currentTime);
    time.draw(currentTime,gameArgs.timeleft);
    ImGui::End();
}

ImFont* scoreDisplay = nullptr;
ImFont* scoreChangeDisplay = nullptr;

std::string with_separators(long long value) {
    std::ostringstream out;
    out.imbue(std::locale(""));  // Name available on your system
    out << std::fixed << value;
    return out.str();
}

Score::Score() {
    scoreDisp.color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    scoreDisp.text = "0";
    scoreChangeDisp.text = "";
}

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

    if (timer < displayUntil && !scoreChangeDisp.text.empty()) {
        constexpr double kFadeDuration = 0.5;
        const double remaining = displayUntil - timer;
        const float fadeAlpha = static_cast<float>(
            std::clamp(remaining / kFadeDuration, 0.0, 1.0));

        ImVec4 fadedColor = scoreChangeDisp.color;
        fadedColor.w *= fadeAlpha;

        ImGui::PushFont(fonts.scoreChangeDisplay);
        const float changeFontSize = ImGui::GetFontSize();
        const ImVec2 changeSize =
            ImGui::CalcTextSize(scoreChangeDisp.text.c_str());
        ImGui::PopFont();

        drawList->AddText(
            fonts.scoreChangeDisplay,
            changeFontSize,
            ImVec2(centerX - changeSize.x * 0.5f, topY + scoreSize.y),
            ImGui::ColorConvertFloat4ToU32(fadedColor),
            scoreChangeDisp.text.c_str());
    }
}

Timer::Timer() {
    timeDisp.color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    timeDisp.text = "0";
    timeChangeDisp.text = "";
}

void Timer::draw(double currentTime, double gameTimer) {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImDrawList* drawList = ImGui::GetForegroundDrawList();

    constexpr float kBottomMargin = 8.0f;
    const float centerX = viewport->Pos.x + viewport->Size.x * 0.5f;
    const float bottomY = viewport->Pos.y + viewport->Size.y - kBottomMargin;

    const std::string timerText = std::to_string(gameTimer);

    ImGui::PushFont(fonts.scoreDisplay);
    const float scoreFontSize = ImGui::GetFontSize();
    const ImVec2 scoreSize = ImGui::CalcTextSize(timerText.c_str());
    ImGui::PopFont();

    const float mainTextY = bottomY - scoreSize.y;
    drawList->AddText(
        fonts.scoreDisplay,
        scoreFontSize,
        ImVec2(centerX - scoreSize.x * 0.5f, mainTextY),
        IM_COL32_WHITE,
        timerText.c_str());

    if (currentTime < displayUntil && !timeChangeDisp.text.empty()) {
        constexpr double kFadeDuration = 0.5;
        const double remaining = displayUntil - currentTime;
        const float fadeAlpha = static_cast<float>(
            std::clamp(remaining / kFadeDuration, 0.0, 1.0));

        ImVec4 fadedColor = timeChangeDisp.color;
        fadedColor.w *= fadeAlpha;

        ImGui::PushFont(fonts.scoreChangeDisplay);
        const float changeFontSize = ImGui::GetFontSize();
        const ImVec2 changeSize =
            ImGui::CalcTextSize(timeChangeDisp.text.c_str());
        ImGui::PopFont();

        drawList->AddText(
            fonts.scoreChangeDisplay,
            changeFontSize,
            ImVec2(centerX - changeSize.x * 0.5f, bottomY),
            ImGui::ColorConvertFloat4ToU32(fadedColor),
            timeChangeDisp.text.c_str());
    }
}