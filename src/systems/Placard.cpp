#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"

namespace placard {

void drawMuseumPlacard(int x, int y, const char* yearTag, const char* headline, float alpha) {
    DrawRectangle(x, y, 160, 28, palette::WithAlpha(palette::ArchiveGraphite, 0.85f * alpha));
    DrawRectangleLines(x, y, 160, 28, palette::WithAlpha(palette::ArchiveMuted, alpha));
    if (yearTag) {
        DrawText(yearTag, x + 4, y + 4, 5, palette::WithAlpha(palette::CapitalGold, alpha));
    }
    if (headline) {
        DrawText(headline, x + 4, y + 14, 6, palette::WithAlpha(palette::ArchiveText, alpha));
    }
}

void drawTerminalCaption(int x, int y, const char* text, float blinkPhase, float alpha) {
    DrawText("[", x, y, 6, palette::WithAlpha(palette::TerminalGreen, alpha));
    DrawText(text ? text : "", x + 5, y, 6, palette::WithAlpha(palette::TerminalGreen, alpha));
    const int tw = text ? MeasureText(text, 6) : 0;
    if (blinkPhase > 0.5f) {
        DrawText("_", x + 5 + tw + 2, y, 6, palette::WithAlpha(palette::TerminalGreen, alpha));
    }
    DrawText("]", x + 5 + tw + 6, y, 6, palette::WithAlpha(palette::TerminalGreen, alpha));
}

void drawNameplate(Vector2 anchor, const char* name, Color accent, float alpha) {
    if (!name) return;
    const int tw = MeasureText(name, 6);
    const int x = px::snap(anchor.x - tw / 2.0f);
    const int y = px::snap(anchor.y);
    DrawRectangle(x - 2, y - 1, tw + 4, 9, palette::WithAlpha(palette::ArchiveDark, 0.8f * alpha));
    DrawRectangle(x - 2, y - 1, tw + 4, 2, palette::WithAlpha(accent, alpha));
    DrawText(name, x, y + 1, 6, palette::WithAlpha(palette::ArchiveText, alpha));
}

void drawSceneHeader(int y, const char* tag, const char* title, float alpha) {
    if (tag) {
        DrawText(tag, 12, y, 5, palette::WithAlpha(palette::CapitalGold, alpha));
    }
    if (title) {
        DrawText(title, 12, y + 8, 8, palette::WithAlpha(palette::ArchiveText, alpha));
    }
    DrawLine(12, y + 20, px::VW - 12, y + 20, palette::WithAlpha(palette::ArchiveMuted, 0.4f * alpha));
}

} // namespace placard
