#ifndef REWINDCHESS_APP_CPP
#define REWINDCHESS_APP_CPP

#include "../core/Game.cpp"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

const int SCREEN_MENU = 0;
const int SCREEN_MATCH = 1;
const int DIALOG_NONE = 0;
const int DIALOG_HELP = 1;
const int DIALOG_NEW_GAME = 2;
const int DIALOG_REWIND = 3;
const int DIALOG_PROMOTION = 4;
const int BUTTON_NORMAL = 0;
const int BUTTON_PRIMARY = 1;
const int BUTTON_DARK = 2;

const int Width = 1360;
const int Height = 1024;
const float BoardX = 80;
const float BoardY = 220;
const float Cell = 70;
const Color Ink{27, 30, 47, 255};
const Color Muted{111, 116, 129, 255};
const Color Paper{246, 243, 235, 255};
const Color Card{255, 254, 250, 255};
const Color Line{225, 222, 213, 255};
const Color Amber{231, 170, 57, 255};
const Color AmberLight{250, 234, 195, 255};
const Color BoardLight{235, 226, 205, 255};
const Color BoardDark{119, 131, 151, 255};
const Color Green{53, 119, 94, 255};
const Color Red{184, 64, 67, 255};
const Color SquareColors[2] = {BoardLight, BoardDark};
const Color PlayerColors[2] = {BoardLight, Ink};

// All raylib types, drawing, mouse input, and image loading stay in this folder.
// The UI asks Game to perform actions; it never edits a board or player counter.
class App {
public:
    int run() {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_HIDDEN);
        InitWindow(Width, Height, "RewindChess | Every move has another possibility");
        if (!IsWindowReady()) throw runtime_error("Could not open the desktop window.");
        SetExitKey(KEY_NULL);
        sizeAndCenterWindow();
        SetTargetFPS(60);
        loadAssets();
        ClearWindowState(FLAG_WINDOW_HIDDEN);

        while (!WindowShouldClose()) {
            keyboard();
            if (IsWindowMinimized() || GetScreenWidth() <= 0 || GetScreenHeight() <= 0) {
                PollInputEvents();
                WaitTime(0.05);
                continue;
            }
            Camera2D camera = prepareFrame();
            BeginDrawing();
            ClearBackground(Ink);
            BeginMode2D(camera);
            DrawRectangle(0, 0, Width, Height, Paper);
            drawHeader();
            if (screen_ == SCREEN_MENU) {
                drawMenu();
            } else {
                drawMatch();
            }
            if (dialog_ != DIALOG_NONE) drawDialog();
            EndMode2D();
            EndDrawing();
        }
        unloadAssets();
        CloseWindow();
        return 0;
    }

private:
    // Convert the mouse to board coordinates and rasterize text at native size.
    Camera2D prepareFrame() {
        float scale = min(GetScreenWidth() / float(Width), GetScreenHeight() / float(Height));
        Vector2 offset{(GetScreenWidth() - Width * scale) / 2, (GetScreenHeight() - Height * scale) / 2};
        float dpi = GetRenderWidth() / float(GetScreenWidth());
        if (scale * dpi != pixelScale_) {
            unloadFonts();
            pixelScale_ = scale * dpi;
        }
        pixelOffset_ = {offset.x * dpi, offset.y * dpi};
        SetMouseScale(1, 1);
        Vector2 mouse = GetMousePosition();
        mouse_ = {(mouse.x - offset.x) / scale, (mouse.y - offset.y) / scale};
        click_ = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        wheel_ = GetMouseWheelMove();
        inputEnabled_ = dialog_ == DIALOG_NONE;
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        return {offset, {0, 0}, 0, scale};
    }

    void sizeAndCenterWindow() {
        int monitor = GetCurrentMonitor();
        Vector2 monitorPosition = GetMonitorPosition(monitor);
        Vector2 dpi = GetWindowScaleDPI();
        int monitorWidth = GetMonitorWidth(monitor);
        int monitorHeight = GetMonitorHeight(monitor);

        // Leave room for the title bar, borders and taskbar at the current DPI.
        int horizontalMargin = int(40 * dpi.x);
        int verticalMargin = int(60 * dpi.y);
        float scale = (monitorWidth - 2 * horizontalMargin) / float(Width);
        float heightScale = (monitorHeight - 2 * verticalMargin) / float(Height);
        if (heightScale < scale) {
            scale = heightScale;
        }
        if (scale > 1) {
            scale = 1;
        }

        int windowWidth = int(Width * scale);
        int windowHeight = int(Height * scale);
        SetWindowMinSize(min(900, windowWidth), min(680, windowHeight));
        SetWindowSize(windowWidth, windowHeight);

        // Center after resizing: the original high-DPI size may be much larger.
        int x = int(monitorPosition.x) + (monitorWidth - GetScreenWidth()) / 2;
        int y = int(monitorPosition.y) + (monitorHeight - GetScreenHeight()) / 2;
        SetWindowPosition(x, y);
    }

    string number(int value) {
        return to_string(value);
    }

    string abilityName(int ability) {
        if (ability == KNIGHT_SWAP) return "Knight Swap";
        if (ability == BISHOP_STEP) return "Bishop Step";
        if (ability == PAWN_STRIKE) return "Pawn Strike";
        return "Normal moves";
    }

    Rectangle inset(Rectangle box, float amount) {
        return {box.x + amount, box.y + amount, box.width - 2 * amount, box.height - 2 * amount};
    }

    Game game_;
    int screen_ = SCREEN_MENU;
    int dialog_ = DIALOG_NONE;
    int chosenMode_ = PRACTICE_MODE;
    class SizedFont {
    public:
        int pixels;
        bool bold;
        Font font;

        SizedFont(int pixelSize, bool isBold, Font loadedFont) {
            pixels = pixelSize;
            bold = isBold;
            font = loadedFont;
        }
    };
    string fontFiles_[2];
    vector<SizedFont> fonts_;
    Texture2D pieces_[2][7]{};
    float pixelScale_ = 1;
    Vector2 pixelOffset_{};
    Vector2 mouse_{};
    bool click_ = false;
    bool inputEnabled_ = true;
    bool flipped_ = false;
    float wheel_ = 0;
    Square selected_;
    int ability_ = NO_ABILITY;
    Move promotion_;
    vector<Move> selectedMoves_;
    int historyScroll_ = 0;
    int branchScroll_ = 0;
    int timelineStart_ = 0;
    string notice_;
    double noticeUntil_ = 0;

    void loadAssets() {
        string assets = string(GetApplicationDirectory()) + "assets/";
        if (!DirectoryExists((assets + "pieces").c_str())) {
            assets = string(GetWorkingDirectory()) + "/assets/";
        }
        if (!DirectoryExists((assets + "pieces").c_str())) {
            throw runtime_error("Missing assets folder beside the program.");
        }
        fontFiles_[0] = assets + "fonts/AtkinsonHyperlegible-Regular.ttf";
        fontFiles_[1] = assets + "fonts/AtkinsonHyperlegible-Bold.ttf";
        for (int side = 0; side < 2; ++side) {
            for (int type = 1; type <= 6; ++type) {
                string prefix = "b";
                if (side == WHITE_PLAYER) {
                    prefix = "w";
                }
                string file = prefix + pieceLetter(type) + ".png";
                pieces_[side][type] = LoadTexture((assets + "pieces/" + file).c_str());
                if (pieces_[side][type].id == 0) throw runtime_error("Could not load piece image: " + file);
                GenTextureMipmaps(&pieces_[side][type]);
                SetTextureFilter(pieces_[side][type], TEXTURE_FILTER_TRILINEAR);
            }
        }
    }

    void unloadAssets() {
        for (int side = 0; side < 2; side++) {
            for (int type = 1; type <= 6; type++) {
                UnloadTexture(pieces_[side][type]);
            }
        }
        unloadFonts();
    }

    void unloadFonts() {
        for (int i = 0; i < int(fonts_.size()); i++) {
            UnloadFont(fonts_[i].font);
        }
        fonts_.clear();
    }

    Font fontFor(float size, bool bold = false) {
        int pixels = max(1, int(round(size * pixelScale_)));
        for (int i = 0; i < int(fonts_.size()); i++) {
            if (fonts_[i].pixels == pixels && fonts_[i].bold == bold) return fonts_[i].font;
        }
        int file = 0;
        if (bold) {
            file = 1;
        }
        Font font = LoadFontEx(fontFiles_[file].c_str(), pixels, nullptr, 0);
        if (font.texture.id == 0 || font.texture.id == GetFontDefault().texture.id) {
            throw runtime_error("Could not load the interface font.");
        }
        // Each glyph is already rasterized at its final pixel size, including
        // antialiasing. Point filtering keeps that coverage sharp at a 1:1 scale.
        SetTextureFilter(font.texture, TEXTURE_FILTER_POINT);
        fonts_.push_back(SizedFont(pixels, bold, font));
        return font;
    }

    Vector2 measure(const string &value, float size, bool bold = false) {
        Font font = fontFor(size, bold);
        return MeasureTextEx(font, value.c_str(), font.baseSize / pixelScale_, 0);
    }

    void text(const string &value, float x, float y, float size, Color color, bool bold = false) {
        Font font = fontFor(size, bold);
        // Anchor text to whole physical pixels so fractional layout scales don't
        // soften its edges. Glyph advances also remain whole pixels.
        Vector2 position{(round(x * pixelScale_ + pixelOffset_.x) - pixelOffset_.x) / pixelScale_,
                         (round(y * pixelScale_ + pixelOffset_.y) - pixelOffset_.y) / pixelScale_};
        DrawTextEx(font, value.c_str(), position, font.baseSize / pixelScale_, 0, color);
    }

    void paragraph(const string &value, Rectangle bounds, float size, Color color) {
        istringstream words(value);
        string word, line;
        float y = bounds.y;
        while (words >> word) {
            string candidate = word;
            if (!line.empty()) {
                candidate = line + " " + word;
            }
            if (!line.empty() && measure(candidate, size).x > bounds.width) {
                text(line, bounds.x, y, size, color);
                y += size * 1.35f;
                line = word;
            } else {
                line = candidate;
            }
        }
        if (!line.empty()) {
            text(line, bounds.x, y, size, color);
        }
    }

    void panel(Rectangle bounds, Color color) {
        DrawRectangleRounded({bounds.x, bounds.y + 3, bounds.width, bounds.height}, 0.05f, 8,
                             Fade(Ink, 0.035f));
        DrawRectangleRounded(bounds, 0.05f, 8, color);
        DrawRectangleRoundedLinesEx(bounds, 0.05f, 8, 1, Line);
    }

    bool hit(Rectangle bounds) const {
        return inputEnabled_ && CheckCollisionPointRec(mouse_, bounds);
    }

    bool clicked(Rectangle bounds) {
        if (!hit(bounds)) return false;
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        return click_;
    }

    // Keep list positions between the first and last visible entry.
    int limit(int value, int last) { return min(max(value, 0), last); }

    int scrollList(int position, int last, Rectangle area, int speed = 2) {
        if (hit(area)) position -= int(wheel_ * speed);
        return limit(position, last);
    }

    bool listItem(Rectangle bounds, const string &label, bool selected, int size, Vector2 padding) {
        if (selected || hit(bounds)) {
            Color fill = Paper;
            if (selected) fill = AmberLight;
            DrawRectangleRounded(bounds, 0.2f, 6, fill);
        }
        text(label, bounds.x + padding.x, bounds.y + padding.y, size, Ink, selected);
        return clicked(bounds);
    }

    bool button(Rectangle bounds, const string &label, int style = BUTTON_NORMAL, bool enabled = true) {
        bool hover = enabled && hit(bounds);
        Color backgrounds[] = {Card, Amber, Ink};
        Color labels[] = {Ink, Ink, Card};
        float brightness[] = {-0.06f, -0.06f, 0.14f};
        Color fill = backgrounds[style], fg = labels[style];
        if (!enabled) {
            fill = {233, 230, 222, 255};
            fg = {162, 160, 154, 255};
        }
        if (hover) fill = ColorBrightness(fill, brightness[style]);
        DrawRectangleRounded(bounds, 0.15f, 8, fill);
        if (style == BUTTON_NORMAL) {
            DrawRectangleRoundedLinesEx(bounds, 0.15f, 8, 1, Line);
        }
        float size = 19;
        if (bounds.height < 32) {
            size = 16;
        }
        Vector2 measured = measure(label, size, true);
        text(label, bounds.x + (bounds.width - measured.x) / 2, bounds.y + (bounds.height - size) / 2 - 1,
             size, fg, true);
        return enabled && clicked(bounds);
    }

    void drawPiece(Piece piece, Rectangle bounds) {
        if (piece.empty()) return;
        Texture2D image = pieces_[piece.side][piece.type];
        Rectangle target = inset(bounds, bounds.width * 0.075f);
        DrawTexturePro(image, {0, 0, float(image.width), float(image.height)}, target, {0, 0}, 0, WHITE);
    }

    void drawHeader() {
        DrawRectangle(0, 0, Width, 80, Ink);
        DrawCircleLines(56, 40, 16, Amber);
        DrawLineEx({56, 28}, {56, 40}, 2, Amber);
        DrawLineEx({56, 40}, {46, 44}, 2, Amber);
        text("Rewind", 85, 23, 31, Card, true);
        text("Chess", 184, 23, 31, Amber, true);
        text("EVERY MOVE HAS ANOTHER POSSIBILITY", 302, 34, 14, {167, 172, 187, 255});
        if (button({1028, 22, 108, 38}, "How to play", BUTTON_DARK)) {
            dialog_ = DIALOG_HELP;
        }
        if (screen_ == SCREEN_MATCH) {
            if (button({1152, 22, 160, 38}, "New game", BUTTON_PRIMARY)) {
                dialog_ = DIALOG_NEW_GAME;
            }
        } else {
            text("LOCAL TWO-PLAYER CHESS", 1154, 36, 12, Amber);
        }
    }

    void drawMenu() {
        panel({48, 122, 570, 846}, Ink);
        text("CHESS WITH A TIME MACHINE", 90, 166, 17, Amber, true);
        text("A better move.", 86, 217, 62, Card, true);
        text("A new timeline.", 86, 285, 62, Card, true);
        paragraph("Revisit a decision. Try another idea. Keep every possibility.", {90, 374, 440, 80}, 23,
                  {190, 194, 205, 255});
        State start = initialState();
        float cell = 43, bx = 160, by = 470;
        DrawRectangleRounded({bx - 12, by - 12, cell * 8 + 24, cell * 8 + 24}, 0.03f, 8, {54, 59, 79, 255});
        for (int r = 0; r < 8; ++r) {
            for (int c = 0; c < 8; ++c) {
                Rectangle tile{bx + c * cell, by + r * cell, cell, cell};
                DrawRectangleRec(tile, SquareColors[(r + c) % 2]);
                drawPiece(start.board[r][c], tile);
            }
        }
        DrawLineEx({130, 874}, {530, 874}, 3, {104, 111, 132, 255});
        DrawLineEx({330, 874}, {390, 922}, 3, Amber);
        DrawLineEx({390, 922}, {530, 922}, 3, Amber);
        for (int i = 0; i < 6; i++) {
            Color dotColor = {104, 111, 132, 255};
            if (i < 3) {
                dotColor = Card;
            }
            DrawCircle(130 + 80 * i, 874, 6, dotColor);
        }
        for (int i = 0; i < 3; ++i) {
            DrawCircle(390 + 70 * i, 922, 6, Amber);
        }
        text("The original game is always there.", 90, 987, 17, Muted);

        text("Choose your game", 682, 148, 42, Ink, true);
        paragraph("Two players, one board, more possibilities.", {684, 207, 590, 36}, 22, Muted);
        string limits[] = {"5 rewinds each", "1 rewind each", "1 rewind + 1 special move each"};
        string descriptions[] = {"Explore ideas and learn from every decision.",
                                 "A serious game. Make your one takeback count.",
                                 "Three powers to choose from. One surprise per player."};
        for (int i = 0; i < 3; ++i) {
            Rectangle card{682, 272.0f + 162 * i, 630, 140};
            bool chosen = chosenMode_ == i;
            Color cardColor = Card;
            Color dotColor = Line;
            Color limitColor = Green;
            if (chosen) {
                cardColor = AmberLight;
                dotColor = Amber;
                limitColor = Ink;
            }
            panel(card, cardColor);
            if (chosen) {
                DrawRectangleRoundedLinesEx(card, 0.05f, 8, 2, Amber);
            }
            DrawCircle(int(card.x + 30), int(card.y + 32), 9, dotColor);
            if (chosen) {
                DrawCircle(int(card.x + 30), int(card.y + 32), 4, Ink);
            }
            text(modeName(i), card.x + 54, card.y + 17, 27, Ink, true);
            text(limits[i], card.x + 25, card.y + 59, 21, limitColor, true);
            text(descriptions[i], card.x + 25, card.y + 99, 19, Muted);
            if (clicked(card)) chosenMode_ = i;
        }
        if (button({682, 796, 630, 62}, "Start game", BUTTON_PRIMARY)) {
            startGame();
        }
        text("Click a piece, then a highlighted square. White moves first.", 704, 884, 20, Muted);
        text("No accounts. No timer. Just you and the board.", 747, 924, 18, Muted);
    }

    void drawMatch() {
        text(modeName(game_.mode()), 48, 100, 25, Ink, true);
        text("LIVE: TIMELINE " + number(game_.activeTimeline()) + " / PLY " +
                 number(int(game_.timelines()[game_.activeTimeline()].size()) - 1),
             704, 107, 16, Muted, true);
        if (button({1194, 96, 118, 32}, "Flip board")) {
            flipped_ = !flipped_;
        }
        bool viewing = game_.previewing();
        Rectangle banner{48, 138, 1264, 36};
        Color bannerColor = {232, 236, 227, 255};
        if (viewing) {
            bannerColor = AmberLight;
        }
        DrawRectangleRounded(banner, 0.2f, 6, bannerColor);
        if (viewing) {
            text("VIEWING TIMELINE " + number(game_.viewedTimeline()) + " / PLY " +
                     number(game_.viewedState()) + " - read-only",
                 64, 147, 16, Ink, true);
            if (button({748, 142, 205, 28}, "Back to live game", BUTTON_NORMAL)) {
                game_.backToLive();
                clearSelection();
            }
            if (button({965, 142, 335, 28}, "Continue from here - 1 rewind", BUTTON_DARK,
                       game_.canRewind(game_.live().turn))) {
                dialog_ = DIALOG_REWIND;
            }
        } else {
            text("LIVE GAME", 64, 147, 16, Green, true);
            string message = "Click a piece to see its legal moves. Browse any saved position below.";
            Color messageColor = Muted;
            if (GetTime() < noticeUntil_) {
                message = notice_;
                messageColor = Red;
            }
            text(message, 185, 147, 16, messageColor);
        }
        drawBoard();
        panel({704, 184, 608, 82}, Ink);
        Color statusColor = Green;
        if (game_.finished()) {
            statusColor = Amber;
        }
        DrawCircle(732, 216, 7, statusColor);
        text(game_.statusText(), 752, 200, 27, Card, true);
        string description = "Player " + number(game_.live().turn + 1) + " / local two-player match";
        if (viewing) {
            description =
                "Preview turn: " + sideName(game_.viewed().turn) + ". Live player pays for a rewind.";
        } else if (game_.finished()) {
            description = "Explore the history, rewind, or start a new game.";
        }
        text(description, 728, 239, 17, {184, 190, 204, 255});
        drawResources();
        drawAbilities();
        drawHistory();
        drawTimelines();
    }

    void drawBoard() {
        panel({48, 184, 624, 660}, Card);
        const State state = game_.viewed();
        int top = BLACK_PLAYER;
        if (flipped_) {
            top = WHITE_PLAYER;
        }
        int bottom = opposite(top);
        drawPlayer(top, state.turn, 189, 194);
        drawPlayer(bottom, state.turn, 806, 812);
        bool check = isInCheck(state, state.turn);
        for (int r = 0; r < 8; ++r) {
            for (int c = 0; c < 8; ++c) {
                Square square(r, c);
                if (flipped_) {
                    square = Square(7 - r, 7 - c);
                }
                Rectangle tile{BoardX + c * Cell, BoardY + r * Cell, Cell, Cell};
                DrawRectangleRec(tile, SquareColors[(r + c) % 2]);
                if (state.lastMove.from.sameAs(square) || state.lastMove.to.sameAs(square)) {
                    DrawRectangleRec(tile, Fade(Amber, 0.43f));
                }
                if (square.sameAs(selected_)) {
                    DrawRectangleRec(tile, Fade(Amber, 0.75f));
                }
                Piece piece = state.at(square);
                if (check && piece.type == KING && piece.side == state.turn) {
                    DrawRectangleRec(tile, Fade(Red, 0.7f));
                }
                int targetMove = -1;
                for (int i = 0; i < int(selectedMoves_.size()); i++) {
                    if (selectedMoves_[i].to.sameAs(square)) {
                        targetMove = i;
                        break;
                    }
                }
                bool target = targetMove >= 0;
                drawPiece(piece, tile);
                if (target) {
                    if (piece.empty()) {
                        DrawCircle(int(tile.x + Cell / 2), int(tile.y + Cell / 2), 9, Fade(Ink, 0.25f));
                    } else {
                        DrawRing({tile.x + Cell / 2, tile.y + Cell / 2}, Cell / 2 - 6, Cell / 2 - 2, 0, 360,
                                 48, Fade(Ink, 0.5f));
                    }
                }
                if (hit(tile) && !game_.previewing() && !game_.finished()) {
                    if (target || (!piece.empty() && piece.side == state.turn)) {
                        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
                    }
                    if (click_) {
                        if (target) {
                            Move move = selectedMoves_[targetMove];
                            if (move.promotion != NO_PIECE) {
                                promotion_ = move;
                                dialog_ = DIALOG_PROMOTION;
                            } else {
                                commit(move);
                            }
                            // The board is a local copy, so this frame can finish drawing safely.
                        } else if (!piece.empty() && piece.side == state.turn) {
                            select(square);
                        } else {
                            clearSelection();
                            inform("Choose a highlighted square for a legal move.");
                        }
                    }
                }
                if (c == 0) {
                    text(number(8 - square.row), 60, tile.y + 25, 17, Muted, true);
                }
                if (r == 7) {
                    text(string(1, char('a' + square.col)), tile.x + 29, 785, 17, Muted, true);
                }
            }
        }
        DrawRectangleLinesEx({BoardX, BoardY, Cell * 8, Cell * 8}, 1, Fade(Ink, 0.2f));
    }

    void drawPlayer(int side, int turn, float imageY, float labelY) {
        drawPiece(Piece(KING, side), {76, imageY, 28, 28});
        text(sideName(side) + " / Player " + number(side + 1), 114, labelY, 18, Ink, true);
        string status = "WAITING";
        Color color = Muted;
        if (turn == side) {
            status = "TO MOVE";
            color = Green;
        }
        text(status, 552, labelY + 3, 14, color, true);
    }

    void resourceCount(int left, int total, float x, float y) {
        Color color = Muted;
        if (left > 0) color = Green;
        text(number(left) + " / " + number(total) + " left", x, y, 20, color, true);
    }

    void drawResources() {
        panel({704, 280, 608, 124}, Card);
        text("Match resources", 728, 296, 21, Ink, true);
        text("REWINDS", 978, 301, 14, Muted, true);
        text("ABILITY", 1161, 301, 14, Muted, true);
        for (int i = 0; i < 2; ++i) {
            int side = i;
            float y = 330.0f + i * 34;
            DrawCircle(736, int(y + 10), 6, PlayerColors[side]);
            DrawCircleLines(736, int(y + 10), 6, Muted);
            text(sideName(side), 754, y, 20, Ink, true);
            resourceCount(game_.rewindsLeft(side), game_.rewindLimit(), 980, y);
            if (game_.mode() == ABILITIES_MODE) {
                resourceCount(game_.abilitiesLeft(side), 1, 1164, y);
            } else {
                text("--", 1164, y, 20, Muted, true);
            }
        }
    }

    void drawAbilities() {
        panel({704, 418, 608, 154}, Ink);
        if (game_.mode() != ABILITIES_MODE) {
            text("Every rewind opens a new timeline.", 728, 438, 23, Amber, true);
            paragraph(
                "Browse history for free. Continue from a saved position to spend one rewind. Your old game stays intact.",
                {728, 476, 550, 70}, 21, {200, 204, 215, 255});
            return;
        }
        string title = "Choose a special move";
        if (ability_ != NO_ABILITY) {
            title = abilityName(ability_) + " selected";
        }
        text(title, 728, 434, 22, Amber, true);
        bool enabled = !game_.previewing() && !game_.finished() && game_.abilitiesLeft(game_.live().turn) > 0;
        int choices[] = {KNIGHT_SWAP, BISHOP_STEP, PAWN_STRIKE};
        for (int i = 0; i < 3; ++i) {
            int choice = choices[i];
            int style = BUTTON_NORMAL;
            if (ability_ == choice) {
                style = BUTTON_PRIMARY;
            }
            if (button({728.0f + i * 186, 472, 174, 36}, abilityName(choice), style, enabled)) {
                if (ability_ == choice) {
                    ability_ = NO_ABILITY;
                } else {
                    ability_ = choice;
                }
                if (selected_.valid()) {
                    select(selected_);
                }
            }
        }
        string hints[] = {
            "Pick a power, then a piece. Only a legal move spends it.",
            "Knight: swap with a friendly piece one L-jump away.",
            "Bishop: one square up, down, left or right.",
            "Pawn: capture the enemy directly one square ahead."};
        string hint = hints[ability_];
        if (ability_ == NO_ABILITY && !enabled) {
            hint = "One shared ability per player. Used powers stay spent.";
        }
        text(hint, 728, 528, 18, {200, 204, 215, 255});
        if (ability_ != NO_ABILITY) {
            text("Click the selected power again, or press Esc, for normal moves.", 728, 550, 15,
                 {167, 173, 189, 255});
        }
    }

    void drawHistory() {
        panel({704, 586, 608, 258}, Card);
        text("Moves", 728, 604, 24, Ink, true);
        text("Timeline " + number(game_.viewedTimeline()), 817, 610, 17, Muted);
        if (game_.canClaimDraw() && button({1073, 600, 214, 32}, "Claim draw", BUTTON_NORMAL)) {
            game_.claimDraw();
        }
        text("#", 735, 647, 16, Muted, true);
        text("WHITE", 796, 647, 14, Muted, true);
        text("BLACK", 1046, 647, 14, Muted, true);
        const vector<State> &timeline = game_.timelines()[game_.viewedTimeline()];
        int rows = int(timeline.size()) / 2;
        int maxScroll = max(0, rows - 5);
        historyScroll_ = scrollList(historyScroll_, maxScroll, {704, 641, 608, 195});
        if (rows == 0) {
            text("Your first move starts the story.", 795, 733, 22, Muted);
        }
        for (int row = historyScroll_; row < min(rows, historyScroll_ + 5); ++row) {
            float y = 676.0f + (row - historyScroll_) * 31;
            text(number(row + 1) + ".", 735, y + 3, 18, Muted);
            for (int side = 0; side < 2; ++side) {
                int state = 1 + row * 2 + side;
                if (state >= int(timeline.size())) continue;
                Rectangle cell{784.0f + side * 250, y, 240, 29};
                bool selected = state == game_.viewedState();
                if (listItem(cell, timeline[state].moveText, selected, 20, {12, 3})) {
                    preview(game_.viewedTimeline(), state);
                }
            }
        }
        if (maxScroll > 0) {
            float track = 150;
            DrawRectangle(1296, 678, 3, int(track), Line);
            DrawRectangle(1296, 678 + int(track * historyScroll_ / (maxScroll + 1)), 3,
                          max(8, int(track / (maxScroll + 1))), Muted);
        }
    }

    void drawTimelines() {
        panel({48, 864, 1264, 136}, Card);
        text("Timeline browser", 70, 881, 23, Ink, true);
        text("Looking is free. Continuing costs one rewind. Used resources never come back.", 350, 886, 17,
             Muted);
        int total = int(game_.timelines().size());
        branchScroll_ = scrollList(branchScroll_, max(0, total - 2), {48, 914, 235, 78}, 1);
        for (int i = branchScroll_; i < min(total, branchScroll_ + 2); ++i) {
            Rectangle row{64, 920.0f + (i - branchScroll_) * 33, 222, 29};
            bool viewed = i == game_.viewedTimeline();
            string label = "Timeline " + number(i);
            if (i == game_.activeTimeline()) {
                label += "  / live";
            }
            if (listItem(row, label, viewed, 18, {10, 5})) {
                preview(i, int(game_.timelines()[i].size()) - 1);
                timelineStart_ = max(0, game_.viewedState() - 10);
            }
        }
        if (total > 2) {
            text("Scroll branches", 73, 982, 12, Muted);
        }
        int viewedTimeline = game_.viewedTimeline();
        const vector<State> &timeline = game_.timelines()[viewedTimeline];
        int maxStart = max(0, int(timeline.size()) - 11);
        if (hit({296, 914, 1000, 62}) && wheel_ != 0) {
            timelineStart_ -= int(wheel_ * 2);
        }
        if (button({302, 924, 32, 35}, "<", BUTTON_NORMAL, timelineStart_ > 0)) {
            --timelineStart_;
        }
        if (button({1258, 924, 32, 35}, ">", BUTTON_NORMAL, timelineStart_ < maxStart)) {
            ++timelineStart_;
        }
        timelineStart_ = limit(timelineStart_, maxStart);
        for (int i = timelineStart_; i < min(int(timeline.size()), timelineStart_ + 11); ++i) {
            Rectangle chip{345.0f + (i - timelineStart_) * 82, 924, 74, 35};
            bool live = viewedTimeline == game_.activeTimeline() && i == int(timeline.size()) - 1;
            bool viewed = i == game_.viewedState();
            bool copied = game_.parentTimelineIds()[viewedTimeline] >= 0 &&
                          i <= game_.forkStateIndices()[viewedTimeline];
            Color chipColor = Card;
            if (live) {
                chipColor = Amber;
            } else if (hit(chip)) {
                chipColor = Paper;
            }
            DrawRectangleRounded(chip, 0.15f, 6, chipColor);
            if (copied) {
                for (int x = 0; x < 70; x += 10) {
                    DrawLine(int(chip.x + x), int(chip.y), int(chip.x + x + 5), int(chip.y), Muted);
                    DrawLine(int(chip.x + x), int(chip.y + 35), int(chip.x + x + 5), int(chip.y + 35), Muted);
                }
            } else {
                DrawRectangleRoundedLinesEx(chip, 0.15f, 6, 1, Line);
            }
            if (viewed) {
                DrawRectangleRoundedLinesEx(inset(chip, -2), 0.15f, 6, 2, Ink);
            }
            string label = "Start";
            if (i != 0) {
                label = timeline[i].moveText;
            }
            float size = 17;
            if (label.size() > 7) {
                size = 12;
            } else if (label.size() > 5) {
                size = 14;
            }
            Vector2 measured = measure(label, size, live);
            text(label, chip.x + (chip.width - measured.x) / 2, chip.y + 9, size, Ink, live);
            if (clicked(chip)) preview(viewedTimeline, i);
        }
        string origin = "Original game";
        if (viewedTimeline != 0) {
            origin = "Branched from Timeline " + number(game_.parentTimelineIds()[viewedTimeline]) +
                     " at ply " + number(game_.forkStateIndices()[viewedTimeline]);
        }
        text(origin + "  /  dashed = copied moves  /  amber = live position", 345, 977, 15, Muted);
    }

    void drawDialog() {
        DrawRectangle(0, 80, Width, Height - 80, Fade(Ink, 0.58f));
        inputEnabled_ = true;
        bool help = dialog_ == DIALOG_HELP;
        Rectangle box = {390, 300, 580, 378};
        if (help) {
            box = {340, 168, 680, 708};
        }
        panel(box, Card);
        float x = box.x + 32, y = box.y + 30;
        if (help) {
            text("How to play", x, y, 36, Ink, true);
            text("01  Make your move", x, y + 66, 23, Ink, true);
            paragraph(
                "Two people share the board. Click your piece, then a highlighted square. Castling, en passant and all four promotions are supported.",
                {x, y + 104, 612, 100}, 21, Muted);
            text("02  Explore another possibility", x, y + 211, 23, Ink, true);
            paragraph(
                "Click a move or timeline to preview it for free. Continue from here creates a new branch and costs the live player's rewind. The preview's turn determines who plays next.",
                {x, y + 250, 612, 100}, 21, Muted);
            text("03  One power. One opportunity.", x, y + 366, 23, Ink, true);
            paragraph(
                "In Abilities mode, spend your one power to swap a knight with a friendly piece an L-jump away, step a bishop one square straight, or capture ahead with a pawn. Rewinds never refund powers.",
                {x, y + 405, 612, 100}, 21, Muted);
            text("Arrows: history / End: live / F: flip / F11: fullscreen", x, y + 526, 20, Ink, true);
            text("Esc: cancel a selection or dialog. Scroll lists to see more.", x, y + 563, 20, Muted);
            if (button({x, box.y + box.height - 80, 612, 48}, "Got it", BUTTON_PRIMARY)) {
                dialog_ = DIALOG_NONE;
            }
        } else if (dialog_ == DIALOG_NEW_GAME) {
            text("Start a new game?", x, y, 34, Ink, true);
            paragraph("The current match and its timelines will be cleared when you start your next game.",
                      {x, y + 66, 510, 90}, 23, Muted);
            if (button({x, y + 160, 516, 48}, "Choose a mode", BUTTON_PRIMARY)) {
                screen_ = SCREEN_MENU;
                dialog_ = DIALOG_NONE;
                clearSelection();
            }
            if (button({x, y + 230, 516, 48}, "Keep playing")) {
                dialog_ = DIALOG_NONE;
            }
        } else if (dialog_ == DIALOG_REWIND) {
            int payer = game_.live().turn;
            text("Open a new timeline?", x, y, 34, Ink, true);
            paragraph(sideName(payer) + " will spend 1 rewind (" + number(game_.rewindsLeft(payer)) +
                          " left). The original timeline stays saved. " + sideName(game_.viewed().turn) +
                          " plays next.",
                      {x, y + 66, 510, 100}, 23, Muted);
            if (button({x, y + 190, 516, 48}, "Use 1 rewind and continue", BUTTON_PRIMARY)) {
                if (!game_.rewind(payer)) {
                    inform(game_.error());
                } else {
                    clearSelection();
                    ability_ = NO_ABILITY;
                    branchScroll_ = max(0, game_.activeTimeline() - 1);
                }
                dialog_ = DIALOG_NONE;
            }
            if (button({x, y + 254, 516, 44}, "Cancel")) {
                dialog_ = DIALOG_NONE;
            }
        } else if (dialog_ == DIALOG_PROMOTION) {
            text("Choose your promotion", x, y, 33, Ink, true);
            text("Queen, rook, bishop or knight?", x, y + 54, 22, Muted);
            int choices[] = {QUEEN, ROOK, BISHOP, KNIGHT};
            string names[] = {"Queen", "Rook", "Bishop", "Knight"};
            for (int i = 0; i < 4; ++i) {
                Rectangle item{x + i * 130, y + 106, 118, 128};
                Color itemColor = Paper;
                if (hit(item)) {
                    itemColor = AmberLight;
                }
                panel(item, itemColor);
                drawPiece(Piece(choices[i], game_.live().turn), {item.x + 17, item.y + 4, 84, 84});
                text(names[i], item.x + 22, item.y + 95, 20, Ink, true);
                if (clicked(item)) {
                    promotion_.promotion = choices[i];
                    dialog_ = DIALOG_NONE;
                    commit(promotion_);
                    return;
                }
            }
            if (button({x, y + 264, 516, 44}, "Cancel")) {
                dialog_ = DIALOG_NONE;
            }
        }
    }

    void keyboard() {
        if (IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (dialog_ != DIALOG_NONE) {
                dialog_ = DIALOG_NONE;
            } else {
                clearSelection();
                ability_ = NO_ABILITY;
            }
        }
        if (dialog_ != DIALOG_NONE || screen_ != SCREEN_MATCH) return;
        if (IsKeyPressed(KEY_F)) {
            flipped_ = !flipped_;
        }
        if (IsKeyPressed(KEY_END)) {
            game_.backToLive();
            clearSelection();
            ability_ = NO_ABILITY;
        }
        if (IsKeyPressed(KEY_HOME)) {
            preview(game_.viewedTimeline(), 0);
        }
        if (IsKeyPressed(KEY_LEFT)) {
            preview(game_.viewedTimeline(), max(0, game_.viewedState() - 1));
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            preview(game_.viewedTimeline(),
                    min(int(game_.timelines()[game_.viewedTimeline()].size()) - 1, game_.viewedState() + 1));
        }
    }

    void clearSelection() {
        selected_ = Square();
        selectedMoves_.clear();
    }

    void select(Square square) {
        selected_ = square;
        selectedMoves_.clear();
        vector<Move> moves = game_.availableMoves(ability_);
        for (int i = 0; i < int(moves.size()); i++) {
            if (moves[i].from.sameAs(square)) {
                selectedMoves_.push_back(moves[i]);
            }
        }
        if (selectedMoves_.empty()) {
            if (ability_ == NO_ABILITY) {
                inform("This piece has no legal moves.");
            } else {
                inform("No legal " + abilityName(ability_) +
                       " here. Choose another piece or cancel the power.");
            }
        }
    }

    void commit(const Move &move) {
        if (!game_.play(move)) {
            inform(game_.error());
        } else {
            ability_ = NO_ABILITY;
            historyScroll_ = max(0, (int(game_.timelines()[game_.activeTimeline()].size()) / 2) - 5);
            timelineStart_ = max(0, game_.viewedState() - 10);
        }
        clearSelection();
    }

    void preview(int timeline, int state) {
        if (game_.preview(timeline, state)) {
            clearSelection();
            ability_ = NO_ABILITY;
            historyScroll_ = max(0, (state - 1) / 2 - 2);
            if (state < timelineStart_ || state > timelineStart_ + 10) {
                timelineStart_ = max(0, state - 5);
            }
        }
    }

    void inform(const string &message) {
        notice_ = message;
        noticeUntil_ = GetTime() + 4;
    }

    void startGame() {
        game_.newGame(chosenMode_);
        screen_ = SCREEN_MATCH;
        dialog_ = DIALOG_NONE;
        clearSelection();
        ability_ = NO_ABILITY;
        historyScroll_ = 0;
        branchScroll_ = 0;
        timelineStart_ = 0;
        notice_.clear();
        noticeUntil_ = 0;
    }
};

#endif
