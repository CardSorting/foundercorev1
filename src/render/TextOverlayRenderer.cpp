#include "render/TextOverlayRenderer.hpp"
#include "render/Palette.hpp"
#include <cstring>

void TextOverlayRenderer::drawHeadline(const std::string& text, int x, int y, int fontSize, Color color) {
    DrawText(text.c_str(), x, y, fontSize, color);
}

void TextOverlayRenderer::drawSubtitle(const std::string& text, int screenW, int screenH) {
    if (text.empty()) return;

    // Scale font size with resolution, but keep a minimum for readability
    int fontSize = std::max(10, screenH / 40);
    if (screenW < 300) fontSize = 8; // Tiny mode exception

    int tw = MeasureText(text.c_str(), fontSize);
    
    // Multi-line support for tiny screens
    if (tw > screenW - 20) {
        // Simple wrap for now
        fontSize = 7;
        tw = MeasureText(text.c_str(), fontSize);
    }

    int boxW = std::min(screenW - 10, tw + 20);
    int boxH = fontSize + 12;
    int boxX = (screenW - boxW) / 2;
    int boxY = screenH - boxH - (screenH / 12);

    DrawRectangle(boxX, boxY, boxW, boxH, palette::WithAlpha(BLACK, 0.85f));
    DrawRectangleLines(boxX, boxY, boxW, boxH, palette::WithAlpha(palette::ArchiveMuted, 0.6f));
    
    DrawText(text.c_str(), (screenW - tw) / 2, boxY + 6, fontSize, palette::ArchiveText);
}

void TextOverlayRenderer::drawStatus(const std::string& text, int x, int y, Color color) {
    DrawText(text.c_str(), x, y, 10, color);
}
