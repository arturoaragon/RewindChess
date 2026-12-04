#ifndef REWINDCHESS_APP_CPP
#define REWINDCHESS_APP_CPP
#include "../core/Game.cpp"
#include "raylib.h"
#include <stdexcept>
using namespace std;

const int Width = 1024, Height = 760;
const float BoardX = 40, BoardY = 115, Cell = 70;
const Color Ink{27, 30, 47, 255}, Paper{246, 243, 235, 255}, Amber{231, 170, 57, 255};
const Color BoardLight{235, 226, 205, 255}, BoardDark{119, 131, 151, 255};

class App {
public:
    int run() {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
        InitWindow(Width, Height, "RewindChess - Week 6");
        if (!IsWindowReady()) throw runtime_error("Could not open the window.");
        SetExitKey(KEY_NULL);
        SetWindowMinSize(720, 540);
        SetTargetFPS(60);
        loadAssets();
        while (!WindowShouldClose()) {
            if (IsKeyPressed(KEY_ESCAPE)) clearSelection();
            if (IsWindowMinimized()) { PollInputEvents(); WaitTime(0.05); continue; }
            float scale = min(GetScreenWidth() / float(Width), GetScreenHeight() / float(Height));
            Vector2 offset{(GetScreenWidth() - Width * scale) / 2, (GetScreenHeight() - Height * scale) / 2};
            SetMouseScale(1, 1);
            Vector2 mouse = GetMousePosition();
            mouse_ = {(mouse.x - offset.x) / scale, (mouse.y - offset.y) / scale};
            click_ = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
            if (IsKeyPressed(KEY_END)) { game_.backToLive(); clearSelection(); }
            BeginDrawing();
            ClearBackground(Ink);
            BeginMode2D({offset, {0, 0}, 0, scale});
            DrawRectangle(0, 0, Width, Height, Paper);
            DrawRectangle(0, 0, Width, 76, Ink);
            text("Rewind Chess", 36, 20, 32, Amber);
            text("Week 6 / modes and powers", 350, 28, 20, WHITE);
            drawBoard();
            drawControls();
            if (promoting_) drawPromotion();
            if (confirming_) drawConfirmation();
            text(notice_, 40, 710, 18, MAROON);
            EndMode2D();
            EndDrawing();
        }
        unloadAssets();
        CloseWindow();
        return 0;
    }

private:
    Game game_;
    Square selected_;
    Texture2D pieces_[2][7]{};
    Font font_{};
    Vector2 mouse_{};
    bool click_ = false;
    string notice_;
    bool promoting_ = false;
    Move promotion_;
bool confirming_ = false;
int ability_ = NO_ABILITY;


    void loadAssets() {
        string folder = string(GetApplicationDirectory()) + "assets/";
        if (!DirectoryExists(folder.c_str())) folder = string(GetWorkingDirectory()) + "/assets/";
        font_ = LoadFontEx((folder + "fonts/AtkinsonHyperlegible-Regular.ttf").c_str(), 36, nullptr, 0);
        if (font_.texture.id == 0 || font_.texture.id == GetFontDefault().texture.id) {
            throw runtime_error("Missing interface font in assets/fonts.");
        }
        SetTextureFilter(font_.texture, TEXTURE_FILTER_BILINEAR);
        for (int side = 0; side < 2; side++) {
            string prefix = "b";
            if (side == WHITE_PLAYER) prefix = "w";
            for (int type = PAWN; type <= KING; type++) {
                string file = folder + "pieces/" + prefix + pieceLetter(type) + ".png";
                pieces_[side][type] = LoadTexture(file.c_str());
                if (!pieces_[side][type].id) throw runtime_error("Missing piece image: " + file);
                SetTextureFilter(pieces_[side][type], TEXTURE_FILTER_BILINEAR);
            }
        }
    }

    void unloadAssets() {
        UnloadFont(font_);
        for (int side = 0; side < 2; side++) {
            for (int type = PAWN; type <= KING; type++) UnloadTexture(pieces_[side][type]);
        }
    }

    void text(const string &value, float x, float y, float size, Color color = Ink) {
        DrawTextEx(font_, value.c_str(), {x, y}, size, 0, color);
    }

    bool button(Rectangle box, const string &label, bool enabled = true) {
        Color color = Amber;
        if (!enabled) color = LIGHTGRAY;
        DrawRectangleRounded(box, 0.15f, 6, color);
        text(label, box.x + 10, box.y + 8, 19);
        if (enabled && click_ && CheckCollisionPointRec(mouse_, box)) {
            click_ = false;
            return true;
        }
        return false;
    }

    void clearSelection() {
        selected_ = Square();
        promoting_ = false;
confirming_ = false;
ability_ = NO_ABILITY;

    }

    void commit(const Move &move) {
        if (!game_.play(move)) notice_ = game_.error();
        else notice_.clear();
        clearSelection();
    }

    void drawBoard() {
        const State state = game_.viewed();
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                Square square(row, col);
                Rectangle tile{BoardX + col * Cell, BoardY + row * Cell, Cell, Cell};
                Color color = BoardLight;
                if ((row + col) % 2) color = BoardDark;
                DrawRectangleRec(tile, color);
                if (square.sameAs(selected_)) DrawRectangleLinesEx(tile, 4, Amber);
                Piece piece = state.at(square);
                if (!piece.empty()) {
                    Texture2D image = pieces_[piece.side][piece.type];
                    DrawTexturePro(image, {0, 0, float(image.width), float(image.height)},
                                   {tile.x + 5, tile.y + 5, Cell - 10, Cell - 10}, {0, 0}, 0, WHITE);
                }
            }
        }
        if (!click_ || game_.finished() || promoting_ || game_.previewing() || confirming_ || !CheckCollisionPointRec(mouse_, {BoardX, BoardY, Cell * 8, Cell * 8})) return;
        click_ = false;
        Square target(int((mouse_.y - BoardY) / Cell), int((mouse_.x - BoardX) / Cell));
        vector<Move> moves = game_.availableMoves(ability_);
        for (int i = 0; i < int(moves.size()); i++) {
            if (moves[i].from.sameAs(selected_) && moves[i].to.sameAs(target)) {
                if (moves[i].promotion != NO_PIECE) {
                    promotion_ = moves[i];
                    promoting_ = true;
                } else commit(moves[i]);
                return;
            }
        }
        Piece piece = state.at(target);
        selected_ = Square();
        if (!piece.empty() && piece.side == state.turn) selected_ = target;
        else notice_ = "Select your piece, then a valid destination.";
    }

    void drawControls() {
        text(game_.statusText(), 640, 102, 21);
        string labels[] = {"Practice 5", "Match 1", "Powers 1"};
        for (int mode = PRACTICE_MODE; mode <= ABILITIES_MODE; mode++) {
            if (button({640.0f + mode * 114, 154, 108, 34}, labels[mode], !promoting_ && !confirming_)) {
                game_.newGame(mode);
                clearSelection();
            }
        }
        text("White rewinds: " + to_string(game_.rewindsLeft(WHITE_PLAYER)), 640, 220, 19);
        text("Black rewinds: " + to_string(game_.rewindsLeft(BLACK_PLAYER)), 640, 247, 19);
        text("Timeline " + to_string(game_.viewedTimeline()) + " / ply " + to_string(game_.viewedState()), 640, 300, 20);
        if (button({640, 340, 106, 34}, "Previous", !promoting_ && !confirming_ && game_.viewedState() > 0)) {
            browse(game_.viewedTimeline(), game_.viewedState() - 1);
        }
        if (button({753, 340, 106, 34}, "Next", !promoting_ && !confirming_ && game_.viewedState() + 1 < int(game_.timelines()[game_.viewedTimeline()].size()))) {
            browse(game_.viewedTimeline(), game_.viewedState() + 1);
        }
        if (button({866, 340, 114, 34}, "Timeline", !promoting_ && !confirming_)) {
            int timeline = (game_.viewedTimeline() + 1) % int(game_.timelines().size());
            browse(timeline, int(game_.timelines()[timeline].size()) - 1);
        }
        if (button({640, 382, 340, 34}, "Back to live", !promoting_ && !confirming_)) {
            game_.backToLive();
            clearSelection();
        }
        if (button({640, 424, 340, 34}, "Continue from here - 1 rewind", !promoting_ && !confirming_ && game_.canRewind(game_.live().turn))) {
            confirming_ = true;
        }
        if (game_.previewing()) text("Read-only preview", 640, 470, 18, MAROON);
        if (button({640, 610, 340, 34}, "Claim draw", !promoting_ && !confirming_ && game_.canClaimDraw())) game_.claimDraw();
        if (game_.mode() == ABILITIES_MODE) {
            text("Power left: " + to_string(game_.abilitiesLeft(game_.live().turn)), 640, 510, 19);
            string labels[] = {"N Swap", "B Step", "P Strike"};
            int choices[] = {KNIGHT_SWAP, BISHOP_STEP, PAWN_STRIKE};
            bool enabled = !promoting_ && !confirming_ && !game_.previewing() && !game_.finished() && game_.abilitiesLeft(game_.live().turn) > 0;
            for (int i = 0; i < 3; i++) {
                if (button({640.0f + i * 114, 544, 108, 34}, labels[i], enabled)) {
                    if (ability_ == choices[i]) ability_ = NO_ABILITY;
                    else ability_ = choices[i];
                }
            }
            string selected = "Normal move";
            if (ability_ == KNIGHT_SWAP) selected = "Knight Swap: friendly L-jump";
            if (ability_ == BISHOP_STEP) selected = "Bishop Step: one square straight";
            if (ability_ == PAWN_STRIKE) selected = "Pawn Strike: capture ahead";
            text(selected, 640, 584, 17);
        }
        if (button({640, 658, 340, 36}, "New game", !promoting_ && !confirming_)) {
            game_.newGame(game_.mode());
            clearSelection();
            notice_.clear();
        }
    }
    
    void drawPromotion() {
        DrawRectangle(0, 76, Width, Height - 76, Fade(Ink, 0.65f));
        DrawRectangle(220, 245, 585, 220, Paper);
        text("Choose your promotion", 248, 270, 28);
        int choices[] = {QUEEN, ROOK, BISHOP, KNIGHT};
        string names[] = {"Queen", "Rook", "Bishop", "Knight"};
        for (int i = 0; i < 4; i++) {
            if (button({245.0f + i * 135, 345, 123, 50}, names[i])) {
                promotion_.promotion = choices[i];
                commit(promotion_);
            }
        }
        text("Esc cancels", 248, 425, 18);
    }

    void browse(int timeline, int state) {
        if (game_.preview(timeline, state)) clearSelection();
    }

    void drawConfirmation() {
        DrawRectangle(0, 76, Width, Height - 76, Fade(Ink, 0.65f));
        DrawRectangle(220, 245, 585, 250, Paper);
        text("Open a new timeline?", 245, 270, 28);
        text(sideName(game_.live().turn) + " spends one rewind.", 245, 320, 22);
        text("The original timeline stays saved.", 245, 355, 20);
        if (button({245, 412, 260, 45}, "Use rewind")) {
            if (!game_.rewind(game_.live().turn)) notice_ = game_.error();
            clearSelection();
        }
        if (button({520, 412, 260, 45}, "Cancel")) confirming_ = false;
    }

};
#endif
