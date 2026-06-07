#include "render/SpriteMuseum.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include <cstdio>

void SpriteMuseum::update() {
    if (IsKeyPressed(KEY_RIGHT)) currentIndex_++;
    if (IsKeyPressed(KEY_LEFT)) currentIndex_--;
    if (IsKeyPressed(KEY_UP)) currentCategory_++;
    if (IsKeyPressed(KEY_DOWN)) currentCategory_--;
    
    if (IsKeyPressed(KEY_KP_ADD) || IsKeyPressed(KEY_EQUAL)) zoom_ += 0.5f;
    if (IsKeyPressed(KEY_KP_SUBTRACT) || IsKeyPressed(KEY_MINUS)) zoom_ = std::max(1.0f, zoom_ - 0.5f);
}

void SpriteMuseum::draw(float time) {
    ClearBackground(palette::ArchiveDark);
    
    const Vector2 center = {px::VW / 2.0f, px::VH / 2.0f};
    
    DrawText("SPRITE MUSEUM", 10, 10, 10, palette::ArchiveMuted);
    DrawText("UP/DOWN: Category  LEFT/RIGHT: Icon  +/-: Zoom", 10, 25, 5, palette::ArchiveMuted);

    // Draw the icon
    // We'll organize them by category
    const int numCategories = 4;
    currentCategory_ = (currentCategory_ + numCategories) % numCategories;

    char info[256];
    switch (currentCategory_) {
        case 0: // Institutions & Founders
        {
            const int numIcons = 4;
            currentIndex_ = (currentIndex_ + numIcons) % numIcons;
            std::snprintf(info, sizeof(info), "CAT: Institutions | ICON: %d", currentIndex_);
            
            if (currentIndex_ == 0) icon::drawInstitutionTower(center, 40, 60, palette::ArchiveMuted, palette::ResearchBlue, time, 0.5f);
            else if (currentIndex_ == 1) icon::drawFounderBust(center, palette::ArchiveText);
            else if (currentIndex_ == 2) icon::drawFounderBustEx(center, "SAM_A", palette::ArchiveText, time);
            else if (currentIndex_ == 3) icon::drawOpenAINode(center, 50.0f, icon::OpenAIEvolution::ChatGPT, time);
            break;
        }
        case 1: // GPU & Infrastructure
        {
            const int numIcons = 3;
            currentIndex_ = (currentIndex_ + numIcons) % numIcons;
            std::snprintf(info, sizeof(info), "CAT: Infrastructure | ICON: %d", currentIndex_);
            
            if (currentIndex_ == 0) icon::drawGpuBlock(center, 60, 40, palette::ArchiveMuted, time, 0.5f);
            else if (currentIndex_ == 1) icon::drawDataCenterRack(center, 40, 80, time);
            else if (currentIndex_ == 2) icon::drawCloudNode(center, 40, palette::ResearchBlue, time);
            break;
        }
        case 2: // UI Components
        {
            const int numIcons = 3;
            currentIndex_ = (currentIndex_ + numIcons) % numIcons;
            std::snprintf(info, sizeof(info), "CAT: UI | ICON: %d", currentIndex_);
            
            if (currentIndex_ == 0) icon::drawChatWindow({center.x - 60, center.y - 40, 120, 80}, "Is AGI near?", 12, 0.5f, time);
            else if (currentIndex_ == 1) icon::drawAlertPanel(center, 100, 60, 0.5f);
            else if (currentIndex_ == 2) icon::drawTimelineTick(center, true, time);
            break;
        }
        case 3: // Abstract & Effects
        {
            const int numIcons = 3;
            currentIndex_ = (currentIndex_ + numIcons) % numIcons;
            std::snprintf(info, sizeof(info), "CAT: Abstract | ICON: %d", currentIndex_);
            
            if (currentIndex_ == 0) icon::drawTokenStream({center.x - 50, center.y - 50, 100, 100}, 0.8f, palette::ResearchBlue, time);
            else if (currentIndex_ == 1) icon::drawLoadingRing(center, 30.0f, 0.7f, palette::AlertYellow);
            else if (currentIndex_ == 2) icon::drawPixelBloom(center, 40, palette::SignalWhite);
            break;
        }
    }
    
    DrawText(info, 10, px::VH - 20, 5, palette::AlertYellow);
}
