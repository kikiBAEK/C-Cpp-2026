#include <graphics.h>
#include <conio.h>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include <cstring>
#include <windows.h>
#include <string>
#include <cmath>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

// ===================== 可切换棋盘规格 =====================
int GRID = 15;          // 运行时可改：15 或 19
const int CELL = 32;
int MARGIN = 42;
int BOARD_PX = 0;
int WIN_H = 0;

const int EMPTY = 0;
const int STONE_BLACK = 1;
const int STONE_WHITE = 2;

int board[19][19] = { 0 };   // 按最大 19 开数组
int playerColor = STONE_BLACK;
int aiColor = STONE_WHITE;
int difficulty = 1;
int hardDepth = 6;
int useForbidden = 0;
int enableBGM = 1;
int enableSFX = 1;
int timerLevel = 4;
int dualMode = 0;
int gameOver = 0;
int viewing = 0;
int lastR = -1, lastC = -1;
int moveCount = 0;
int hoverR = -1, hoverC = -1;
int pausedGame = 0;
int playerHasMoved = 0;
std::vector<std::pair<int, int>> history;

std::mt19937 rng((unsigned)time(0));

wchar_t exeDir[MAX_PATH] = { 0 };

int timerSeconds[] = { 5, 10, 15, 30, 0 };
int remainTime = 0;
DWORD lastTick = 0;
int isPlayerTurn = 1;
int currentTurn = STONE_BLACK;

void UpdateBoardSize() {
    BOARD_PX = MARGIN * 2 + (GRID - 1) * CELL;
    WIN_H = BOARD_PX + 100;
}

int Center() { return GRID / 2; }

// ===================== 音频 =====================
void GetExeDir() {
    GetModuleFileNameW(NULL, exeDir, MAX_PATH);
    wchar_t* p = wcsrchr(exeDir, L'\\');
    if (p) *(p + 1) = L'\0';
}

void PlayBGM() {
    if (!enableBGM) return;
    wchar_t path[MAX_PATH];
    swprintf_s(path, L"%sbgm.mp3", exeDir);
    wchar_t cmd[MAX_PATH + 64];
    mciSendString(L"close bgm", NULL, 0, NULL);
    swprintf_s(cmd, L"open \"%s\" alias bgm", path);
    mciSendString(cmd, NULL, 0, NULL);
    mciSendString(L"play bgm repeat", NULL, 0, NULL);
}

void StopBGM() {
    mciSendString(L"stop bgm", NULL, 0, NULL);
    mciSendString(L"close bgm", NULL, 0, NULL);
    mciSendString(L"close drop", NULL, 0, NULL);
}

void PlayDropSound() {
    if (!enableSFX) return;
    wchar_t path[MAX_PATH];
    swprintf_s(path, L"%sdrop.mp3", exeDir);
    wchar_t cmd[MAX_PATH + 64];
    mciSendString(L"close drop", NULL, 0, NULL);
    swprintf_s(cmd, L"open \"%s\" alias drop", path);
    mciSendString(cmd, NULL, 0, NULL);
    mciSendString(L"setaudio drop volume to 900", NULL, 0, NULL);
    mciSendString(L"play drop", NULL, 0, NULL);
}

void ResetPlayerTimer() {
    if (timerLevel >= 4) return;
    remainTime = timerSeconds[timerLevel];
    lastTick = GetTickCount();
}

void UpdateTimer() {
    if (timerLevel >= 4 || gameOver) return;
    DWORD now = GetTickCount();
    if (now - lastTick >= 1000) {
        remainTime--;
        lastTick = now;
        if (remainTime <= 0) {
            gameOver = 1;
            viewing = 1;
        }
    }
}

// ===================== 绘制 =====================
void DrawBoard() {
    setfillcolor(RGB(18, 16, 22));
    solidrectangle(0, 0, BOARD_PX, BOARD_PX);

    setfillcolor(RGB(186, 138, 78));
    solidrectangle(MARGIN - 18, MARGIN - 18, BOARD_PX - MARGIN + 18, BOARD_PX - MARGIN + 18);

    setlinecolor(RGB(168, 120, 62));
    for (int i = MARGIN - 15; i < BOARD_PX - MARGIN + 15; i += 4)
        line(MARGIN - 15, i, BOARD_PX - MARGIN + 15, i);
    setlinecolor(RGB(150, 105, 50));
    for (int i = MARGIN - 15; i < BOARD_PX - MARGIN + 15; i += 9)
        line(MARGIN - 15, i, BOARD_PX - MARGIN + 15, i);

    setlinecolor(RGB(180, 140, 60));
    setlinestyle(PS_SOLID, 2);
    rectangle(MARGIN - 16, MARGIN - 16, BOARD_PX - MARGIN + 16, BOARD_PX - MARGIN + 16);

    setlinecolor(RGB(40, 28, 12));
    setlinestyle(PS_SOLID, 5);
    rectangle(MARGIN - 20, MARGIN - 20, BOARD_PX - MARGIN + 20, BOARD_PX - MARGIN + 20);

    setlinestyle(PS_SOLID, 1);
    setlinecolor(RGB(45, 28, 8));
    for (int i = 0; i < GRID; i++) {
        line(MARGIN, MARGIN + i * CELL, MARGIN + (GRID - 1) * CELL, MARGIN + i * CELL);
        line(MARGIN + i * CELL, MARGIN, MARGIN + i * CELL, MARGIN + (GRID - 1) * CELL);
    }

    int dots[3];
    if (GRID == 15) { dots[0] = 3; dots[1] = 7; dots[2] = 11; }
    else { dots[0] = 3; dots[1] = 9; dots[2] = 15; }
    setfillcolor(RGB(35, 20, 6));
    for (int a = 0; a < 3; a++)
        for (int b = 0; b < 3; b++)
            fillcircle(MARGIN + dots[a] * CELL, MARGIN + dots[b] * CELL, 4.5);
}

void DrawPiece(int r, int c, int type, int order = -1) {
    int x = MARGIN + c * CELL;
    int y = MARGIN + r * CELL;
    int rad = CELL / 2 - 1;

    setfillcolor(RGB(30, 20, 8));
    solidcircle(x + 3, y + 3, rad);

    if (type == STONE_BLACK) {
        for (int i = rad; i >= 0; --i) {
            int v = 15 + (rad - i) * 35 / rad;
            setfillcolor(RGB(v, v, v));
            solidcircle(x - (rad - i) * 0.25, y - (rad - i) * 0.25, i);
        }
        setfillcolor(RGB(140, 140, 140));
        solidcircle(x - rad * 0.35, y - rad * 0.35, rad * 0.18);
    }
    else {
        for (int i = rad; i >= 0; --i) {
            int v = 210 + (rad - i) * 40 / rad;
            if (v > 255) v = 255;
            setfillcolor(RGB(v, v, v));
            solidcircle(x - (rad - i) * 0.25, y - (rad - i) * 0.25, i);
        }
        setfillcolor(RGB(255, 255, 255));
        solidcircle(x - rad * 0.32, y - rad * 0.32, rad * 0.22);
    }

    if (r == lastR && c == lastC && !viewing) {
        setfillcolor(RGB(210, 45, 45));
        solidcircle(x, y, 4);
        setlinecolor(RGB(255, 90, 90));
        setlinestyle(PS_SOLID, 1);
        circle(x, y, 7);
    }

    if (viewing && order > 0) {
        setbkmode(TRANSPARENT);
        settextcolor(type == STONE_BLACK ? RGB(240, 240, 240) : RGB(25, 25, 25));
        settextstyle(14, 0, L"Arial");
        wchar_t buf[8];
        swprintf_s(buf, L"%d", order);
        int tw = textwidth(buf);
        outtextxy(x - tw / 2, y - 8, buf);
    }
}

void DrawGhost(int r, int c, int type) {
    int x = MARGIN + c * CELL;
    int y = MARGIN + r * CELL;
    int rad = CELL / 2 - 1;
    setfillcolor(type == STONE_BLACK ? RGB(55, 55, 55) : RGB(195, 195, 195));
    solidcircle(x, y, rad);
    setlinecolor(RGB(140, 140, 140));
    circle(x, y, rad);
}

void DrawCenteredText(int cx, int cy, const wchar_t* text) {
    setbkmode(TRANSPARENT);
    int w = textwidth(text), h = textheight(text);
    outtextxy(cx - w / 2, cy - h / 2, text);
}

void DrawNiceButton(int x, int y, int w, int h, const wchar_t* text, COLORREF bg, bool selected = false) {
    setfillcolor(RGB(10, 10, 16));
    solidroundrect(x + 3, y + 3, x + w + 3, y + h + 3, 12, 12);
    setfillcolor(selected ? RGB(50, 130, 210) : bg);
    solidroundrect(x, y, x + w, y + h, 12, 12);
    setlinecolor(selected ? RGB(140, 190, 255) : RGB(70, 70, 80));
    setlinestyle(PS_SOLID, 1);
    roundrect(x + 1, y + 1, x + w - 1, y + h - 1, 10, 10);
    settextcolor(WHITE);
    settextstyle(19, 0, L"微软雅黑");
    DrawCenteredText(x + w / 2, y + h / 2, text);
}

void DrawTimer() {
    if (timerLevel >= 4 || gameOver) return;
    int cx = BOARD_PX / 2;
    int cy = BOARD_PX + 34;
    setfillcolor(RGB(28, 28, 38));
    solidcircle(cx, cy, 22);
    setlinecolor(RGB(120, 120, 130));
    setlinestyle(PS_SOLID, 3);
    circle(cx, cy, 20);
    settextcolor(WHITE);
    settextstyle(20, 0, L"微软雅黑");
    wchar_t buf[8];
    swprintf_s(buf, L"%d", remainTime);
    DrawCenteredText(cx, cy, buf);
}

void DrawThinking(int percent) {
    int barW = 200;
    int barH = 20;
    int barX = (BOARD_PX - barW) / 2;
    int barY = BOARD_PX + 64;
    setfillcolor(RGB(28, 28, 38));
    solidroundrect(barX, barY, barX + barW, barY + barH, 10, 10);
    setfillcolor(RGB(40, 160, 85));
    solidroundrect(barX, barY, barX + barW * percent / 100, barY + barH, 10, 10);
    settextcolor(WHITE);
    settextstyle(15, 0, L"微软雅黑");
    wchar_t buf[32];
    swprintf_s(buf, L"思考中  %d%%", percent);
    DrawCenteredText(BOARD_PX / 2, BOARD_PX + 74, buf);
}

void RedrawBoard(int showNumbers = 0, int thinkingPercent = -1) {
    BeginBatchDraw();
    setbkcolor(RGB(18, 16, 22));
    cleardevice();
    DrawBoard();
    for (int i = 0; i < (int)history.size(); i++) {
        int r = history[i].first, c = history[i].second;
        DrawPiece(r, c, board[r][c], showNumbers ? i + 1 : -1);
    }
    if (!gameOver && hoverR >= 0 && hoverC >= 0 && board[hoverR][hoverC] == EMPTY)
        DrawGhost(hoverR, hoverC, dualMode ? currentTurn : playerColor);

    DrawNiceButton(35, BOARD_PX + 14, 145, 42, L"撤回", RGB(45, 45, 55));
    const wchar_t* btnText = (gameOver || !playerHasMoved) ? L"回到桌面" : L"暂离";
    DrawNiceButton(BOARD_PX - 180, BOARD_PX + 14, 145, 42, btnText, RGB(45, 45, 55));

    if (timerLevel < 4 && !gameOver) DrawTimer();
    if (thinkingPercent >= 0) DrawThinking(thinkingPercent);

    EndBatchDraw();
}

// ===================== 规则核心（结束顺序） =====================
int CheckFive(int r, int c, int role) {
    const int d[4][2] = { {1,0},{0,1},{1,1},{1,-1} };
    for (int k = 0; k < 4; k++) {
        int cnt = 1;
        for (int s = 1; s < 5; s++) {
            int nr = r + d[k][0] * s, nc = c + d[k][1] * s;
            if (nr < 0 || nr >= GRID || nc < 0 || nc >= GRID || board[nr][nc] != role) break;
            cnt++;
        }
        for (int s = 1; s < 5; s++) {
            int nr = r - d[k][0] * s, nc = c - d[k][1] * s;
            if (nr < 0 || nr >= GRID || nc < 0 || nc >= GRID || board[nr][nc] != role) break;
            cnt++;
        }
        if (cnt >= 5) return 1;
    }
    return 0;
}

int CountDirection(int r, int c, int dr, int dc, int role, int& open) {
    int cnt = 1; open = 0;
    for (int s = 1; s < 6; s++) {
        int nr = r + dr * s, nc = c + dc * s;
        if (nr < 0 || nr >= GRID || nc < 0 || nc >= GRID) break;
        if (board[nr][nc] == role) cnt++;
        else { if (board[nr][nc] == EMPTY) open++; break; }
    }
    for (int s = 1; s < 6; s++) {
        int nr = r - dr * s, nc = c - dc * s;
        if (nr < 0 || nr >= GRID || nc < 0 || nc >= GRID) break;
        if (board[nr][nc] == role) cnt++;
        else { if (board[nr][nc] == EMPTY) open++; break; }
    }
    return cnt;
}

int IsOverline(int r, int c, int role) {
    if (!useForbidden || role != STONE_BLACK) return 0;
    const int d[4][2] = { {1,0},{0,1},{1,1},{1,-1} };
    for (int k = 0; k < 4; k++) {
        int open = 0;
        if (CountDirection(r, c, d[k][0], d[k][1], role, open) >= 6) return 1;
    }
    return 0;
}

int IsDoubleThree(int r, int c, int role) {
    if (!useForbidden || role != STONE_BLACK) return 0;
    int live = 0;
    const int d[4][2] = { {1,0},{0,1},{1,1},{1,-1} };
    for (int k = 0; k < 4; k++) {
        int open = 0;
        if (CountDirection(r, c, d[k][0], d[k][1], role, open) == 3 && open == 2) live++;
    }
    return live >= 2;
}

int IsDoubleFour(int r, int c, int role) {
    if (!useForbidden || role != STONE_BLACK) return 0;
    int fours = 0;
    const int d[4][2] = { {1,0},{0,1},{1,1},{1,-1} };
    for (int k = 0; k < 4; k++) {
        int open = 0;
        if (CountDirection(r, c, d[k][0], d[k][1], role, open) == 4 && open >= 1) fours++;
    }
    return fours >= 2;
}

int IsForbidden(int r, int c, int role) {
    if (!useForbidden || role != STONE_BLACK) return 0;
    if (CheckFive(r, c, role)) return 0;
    return IsOverline(r, c, role) || IsDoubleFour(r, c, role) || IsDoubleThree(r, c, role);
}

int IsBoardFull() {
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++)
            if (board[r][c] == EMPTY) return 0;
    return 1;
}

int HasLegalMove(int role) {
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++) {
            if (board[r][c] != EMPTY) continue;
            if (role == STONE_BLACK && useForbidden && IsForbidden(r, c, role)) continue;
            return 1;
        }
    return 0;
}

/*
 * 结束判定顺序（老师要求）：
 * 1. 本手成五（含满盘最后一手成五）→ 胜
 * 2. 禁手 → 黑负
 * 3. 满盘或下家无合法着法 → 和
 * 返回：0 继续，1 胜，2 负(禁手)，3 和
 */
int JudgeAfterMove(int r, int c, int role) {
    if (CheckFive(r, c, role)) return 1;
    if (IsForbidden(r, c, role)) return 2;
    int nextRole = 3 - role;
    if (IsBoardFull() || !HasLegalMove(nextRole)) return 3;
    return 0;
}

// ===================== 评分与 AI =====================
int ScoreLine(int r, int c, int dr, int dc, int role) {
    int open = 0;
    int cnt = CountDirection(r, c, dr, dc, role, open);
    if (cnt >= 5) return 5000000;
    if (cnt == 4 && open == 2) return 800000;
    if (cnt == 4 && open == 1) return 100000;
    if (cnt == 3 && open == 2) return 60000;
    if (cnt == 3 && open == 1) return 8000;
    if (cnt == 2 && open == 2) return 1500;
    if (cnt == 2 && open == 1) return 150;
    return 0;
}

int EvaluatePoint(int r, int c, int role) {
    const int d[4][2] = { {1,0},{0,1},{1,1},{1,-1} };
    int s = 0;
    for (int k = 0; k < 4; k++) s += ScoreLine(r, c, d[k][0], d[k][1], role);
    return s;
}

int EvaluateBoard() {
    int score = 0;
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++) {
            if (board[r][c] == aiColor) score += EvaluatePoint(r, c, aiColor);
            else if (board[r][c] == playerColor) score -= EvaluatePoint(r, c, playerColor) * 14 / 10;
        }
    return score;
}

int NeedAvoidForbidden() {
    return useForbidden && aiColor == STONE_BLACK;
}

int IsNearStone(int r, int c) {
    if (history.empty()) return 1;
    for (int dr = -2; dr <= 2; dr++)
        for (int dc = -2; dc <= 2; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr, nc = c + dc;
            if (nr >= 0 && nr < GRID && nc >= 0 && nc < GRID && board[nr][nc])
                return 1;
        }
    return 0;
}

int FindAnyLegal(int role, int& outR, int& outC) {
    int avoid = (useForbidden && role == STONE_BLACK);
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++)
            if (board[r][c] == EMPTY && !(avoid && IsForbidden(r, c, role))) {
                outR = r; outC = c;
                return 1;
            }
    return 0;
}

void AI_Easy(int& outR, int& outC) {
    int best = -1;
    std::vector<std::pair<int, int>> cands;
    int avoid = NeedAvoidForbidden();
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++) {
            if (board[r][c]) continue;
            if (!IsNearStone(r, c)) continue;
            if (avoid && IsForbidden(r, c, aiColor)) continue;
            int s = EvaluatePoint(r, c, aiColor) + EvaluatePoint(r, c, playerColor) * 9 / 10;
            if (s > best) { best = s; cands.clear(); cands.push_back({ r, c }); }
            else if (s == best) cands.push_back({ r, c });
        }
    if (cands.empty()) {
        if (!FindAnyLegal(aiColor, outR, outC)) {
            outR = Center(); outC = Center();
        }
        return;
    }
    auto p = cands[rng() % cands.size()];
    outR = p.first; outC = p.second;
}

void AI_Medium(int& outR, int& outC) {
    int best = -1;
    std::vector<std::pair<int, int>> cands;
    int avoid = NeedAvoidForbidden();
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++) {
            if (board[r][c]) continue;
            if (!IsNearStone(r, c)) continue;
            if (avoid && IsForbidden(r, c, aiColor)) continue;
            int s = EvaluatePoint(r, c, aiColor) * 2 + EvaluatePoint(r, c, playerColor);
            if (s > best) { best = s; cands.clear(); cands.push_back({ r, c }); }
            else if (s == best) cands.push_back({ r, c });
        }
    if (cands.empty()) {
        if (!FindAnyLegal(aiColor, outR, outC)) {
            outR = Center(); outC = Center();
        }
        return;
    }
    auto p = cands[rng() % cands.size()];
    outR = p.first; outC = p.second;
}

struct MoveScore { int r, c, score; };
bool cmpMove(const MoveScore& a, const MoveScore& b) { return a.score > b.score; }

int Minimax(int depth, int alpha, int beta, int maximizing, int role) {
    if (depth == 0) return EvaluateBoard();
    std::vector<MoveScore> moves;
    int avoid = (useForbidden && role == STONE_BLACK);
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++)
            if (!board[r][c] && IsNearStone(r, c)) {
                if (avoid && IsForbidden(r, c, role)) continue;
                int sc = EvaluatePoint(r, c, role) + EvaluatePoint(r, c, 3 - role);
                moves.push_back({ r, c, sc });
            }
    if (moves.empty()) return 0;
    std::sort(moves.begin(), moves.end(), cmpMove);

    int limit = 12;
    if ((int)moves.size() < limit) limit = (int)moves.size();

    if (maximizing) {
        int best = -999999999;
        for (int i = 0; i < limit; i++) {
            int mr = moves[i].r, mc = moves[i].c;
            board[mr][mc] = role;
            if (CheckFive(mr, mc, role)) { board[mr][mc] = EMPTY; return 5000000; }
            int v = Minimax(depth - 1, alpha, beta, 0, 3 - role);
            board[mr][mc] = EMPTY;
            if (v > best) best = v;
            if (v > alpha) alpha = v;
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = 999999999;
        for (int i = 0; i < limit; i++) {
            int mr = moves[i].r, mc = moves[i].c;
            board[mr][mc] = role;
            if (CheckFive(mr, mc, role)) { board[mr][mc] = EMPTY; return -5000000; }
            int v = Minimax(depth - 1, alpha, beta, 1, 3 - role);
            board[mr][mc] = EMPTY;
            if (v < best) best = v;
            if (v < beta) beta = v;
            if (beta <= alpha) break;
        }
        return best;
    }
}

void FindBest(int& outR, int& outC, int depth) {
    int best = -999999999;
    outR = Center(); outC = Center();
    int avoid = NeedAvoidForbidden();
    std::vector<std::pair<int, int>> candidates;

    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++)
            if (!board[r][c] && IsNearStone(r, c) && !(avoid && IsForbidden(r, c, aiColor)))
                candidates.push_back({ r, c });

    if (candidates.empty()) {
        FindAnyLegal(aiColor, outR, outC);
        return;
    }

    int total = (int)candidates.size();
    int processed = 0;

    for (int i = 0; i < total; i++) {
        int rr = candidates[i].first, cc = candidates[i].second;
        board[rr][cc] = aiColor;
        if (CheckFive(rr, cc, aiColor)) { board[rr][cc] = EMPTY; outR = rr; outC = cc; return; }
        board[rr][cc] = EMPTY;
    }
    for (int i = 0; i < total; i++) {
        int rr = candidates[i].first, cc = candidates[i].second;
        board[rr][cc] = playerColor;
        if (CheckFive(rr, cc, playerColor)) { board[rr][cc] = EMPTY; outR = rr; outC = cc; return; }
        board[rr][cc] = EMPTY;
    }

    for (int i = 0; i < total; i++) {
        UpdateTimer();
        if (gameOver) return;

        int rr = candidates[i].first, cc = candidates[i].second;
        board[rr][cc] = aiColor;
        int s = Minimax(depth, -999999999, 999999999, 0, playerColor);
        board[rr][cc] = EMPTY;
        if (s > best) { best = s; outR = rr; outC = cc; }

        processed++;
        if (processed % 3 == 0 || processed == total) {
            int percent = total > 0 ? processed * 100 / total : 100;
            RedrawBoard(0, percent);
        }
    }
}

void AI_Hard(int& outR, int& outC) { FindBest(outR, outC, hardDepth); }

// ===================== 对局 =====================
void ShowEndMessage(int result, int role) {
    if (result == 1) {
        if (dualMode)
            MessageBox(GetHWnd(), role == STONE_BLACK ? L"黑棋五连获胜！" : L"白棋五连获胜！", L"游戏结束", MB_OK);
        else if (role == playerColor)
            MessageBox(GetHWnd(), L"恭喜你，五连获胜！", L"游戏结束", MB_OK);
        else
            MessageBox(GetHWnd(), L"AI 五连获胜！", L"游戏结束", MB_OK);
    }
    else if (result == 2) {
        MessageBox(GetHWnd(), L"黑棋禁手，白棋获胜！", L"游戏结束", MB_OK);
    }
    else if (result == 3) {
        MessageBox(GetHWnd(), L"无合法着法 / 棋盘已满，和棋！", L"游戏结束", MB_OK);
    }
}

void DoAIMove() {
    if (dualMode) return;
    isPlayerTurn = 0;
    ResetPlayerTimer();
    RedrawBoard(0, 0);
    Sleep(200);

    int r = Center(), c = Center();

    if (moveCount == 0 && aiColor == STONE_BLACK) {
        r = Center(); c = Center();
    }
    else if (!HasLegalMove(aiColor)) {
        MessageBox(GetHWnd(), L"AI 无合法着法，和棋！", L"游戏结束", MB_OK);
        gameOver = 1; viewing = 1; RedrawBoard(1);
        isPlayerTurn = 1;
        return;
    }
    else {
        if (difficulty == 1) AI_Easy(r, c);
        else if (difficulty == 2) AI_Medium(r, c);
        else AI_Hard(r, c);
    }

    if (gameOver && remainTime <= 0) {
        MessageBox(GetHWnd(), L"时间到，AI 输了！", L"游戏结束", MB_OK);
        RedrawBoard(1);
        isPlayerTurn = 1;
        return;
    }

    if (NeedAvoidForbidden() && IsForbidden(r, c, aiColor)) {
        if (!FindAnyLegal(aiColor, r, c)) {
            MessageBox(GetHWnd(), L"AI 无合法着法，和棋！", L"游戏结束", MB_OK);
            gameOver = 1; viewing = 1; RedrawBoard(1);
            isPlayerTurn = 1;
            return;
        }
    }

    board[r][c] = aiColor;
    history.push_back({ r, c });
    lastR = r; lastC = c;
    moveCount++;
    hoverR = hoverC = -1;
    PlayDropSound();
    RedrawBoard();
    Sleep(120);

    int result = JudgeAfterMove(r, c, aiColor);
    if (result != 0) {
        ShowEndMessage(result, aiColor);
        gameOver = 1; viewing = 1; RedrawBoard(1);
    }

    isPlayerTurn = 1;
    ResetPlayerTimer();
}

// ===================== 菜单 =====================
void DrawMenu() {
    int menuW = 640;
    cleardevice();
    setbkcolor(RGB(18, 16, 22));
    cleardevice();
    setbkmode(TRANSPARENT);

    settextstyle(50, 0, L"微软雅黑");
    settextcolor(RGB(255, 215, 150));
    int titleW = textwidth(L"五子棋");
    int modeW = 160;
    int gap = 28;
    int totalW = titleW + gap + modeW;
    int startX = (menuW - totalW) / 2;

    outtextxy(startX, 28, L"五子棋");

    COLORREF modeColor = pausedGame ? RGB(55, 55, 65) : (dualMode ? RGB(35, 140, 65) : RGB(35, 110, 190));
    DrawNiceButton(startX + titleW + gap, 26, modeW, 54, dualMode ? L"双人对战" : L"人机对战", modeColor, true);

    settextstyle(20, 0, L"微软雅黑");
    settextcolor(RGB(190, 190, 200));

    outtextxy(55, 100, L"棋盘");
    DrawNiceButton(55, 125, 140, 44, L"15 路", RGB(42, 42, 52), GRID == 15);
    DrawNiceButton(215, 125, 140, 44, L"19 路", RGB(42, 42, 52), GRID == 19);

    if (!dualMode) {
        outtextxy(55, 185, L"难度");
        outtextxy(55, 290, L"执子");

        DrawNiceButton(55, 210, 140, 48, L"简单", RGB(42, 42, 52), difficulty == 1);
        DrawNiceButton(215, 210, 140, 48, L"中等", RGB(42, 42, 52), difficulty == 2);
        DrawNiceButton(375, 210, 140, 48, L"困难", RGB(42, 42, 52), difficulty == 3);

        DrawNiceButton(55, 315, 140, 48, L"黑棋", RGB(42, 42, 52), playerColor == STONE_BLACK);
        DrawNiceButton(215, 315, 140, 48, L"白棋", RGB(42, 42, 52), playerColor == STONE_WHITE);
        DrawNiceButton(375, 315, 140, 48, L"随机", RGB(42, 42, 52), playerColor == 0);

        if (difficulty == 3) {
            settextcolor(RGB(190, 190, 200));
            settextstyle(18, 0, L"微软雅黑");
            outtextxy(375, 270, L"深度");

            setfillcolor(RGB(32, 32, 42));
            solidroundrect(445, 265, 485, 298, 8, 8);
            settextcolor(WHITE);
            wchar_t buf[8];
            swprintf_s(buf, L"%d", hardDepth);
            DrawCenteredText(465, 281, buf);

            DrawNiceButton(495, 263, 34, 16, L"▲", RGB(50, 50, 60));
            DrawNiceButton(495, 281, 34, 16, L"▼", RGB(50, 50, 60));
        }
    }

    setfillcolor(pausedGame ? RGB(50, 50, 60) : RGB(42, 42, 52));
    solidroundrect(55, 390, 95, 430, 8, 8);
    if (useForbidden && !pausedGame) {
        setlinecolor(RGB(50, 170, 80));
        setlinestyle(PS_SOLID, 3);
        line(67, 410, 80, 423);
        line(80, 423, 90, 395);
    }
    settextcolor(pausedGame ? RGB(130, 130, 130) : RGB(200, 200, 210));
    settextstyle(20, 0, L"微软雅黑");
    outtextxy(110, 400, L"启用禁手");

    setfillcolor(RGB(42, 42, 52));
    solidroundrect(230, 390, 270, 430, 8, 8);
    if (enableBGM) {
        setlinecolor(RGB(50, 170, 80));
        setlinestyle(PS_SOLID, 3);
        line(242, 410, 255, 423);
        line(255, 423, 265, 395);
    }
    settextcolor(RGB(200, 200, 210));
    outtextxy(285, 400, L"音乐");

    solidroundrect(380, 390, 420, 430, 8, 8);
    if (enableSFX) {
        setlinecolor(RGB(50, 170, 80));
        setlinestyle(PS_SOLID, 3);
        line(392, 410, 405, 423);
        line(405, 423, 415, 395);
    }
    outtextxy(435, 400, L"音效");

    settextcolor(pausedGame ? RGB(130, 130, 130) : RGB(190, 190, 200));
    settextstyle(18, 0, L"微软雅黑");
    outtextxy(55, 460, L"计时器");
    const wchar_t* labels[] = { L"5秒", L"10秒", L"15秒", L"30秒", L"无限制" };
    int baseX = 145;
    for (int i = 0; i < 5; i++) {
        int x = baseX + i * 90;
        COLORREF col = pausedGame ? RGB(50, 50, 60) : (timerLevel == i ? RGB(35, 110, 190) : RGB(42, 42, 52));
        DrawNiceButton(x, 450, 78, 40, labels[i], col, timerLevel == i);
    }

    if (pausedGame) {
        int btnW = 175;
        int gapBtn = 55;
        int totalBtnW = btnW * 2 + gapBtn;
        int btnStartX = (menuW - totalBtnW) / 2;
        DrawNiceButton(btnStartX, 540, btnW, 56, L"继续游戏", RGB(35, 140, 65));
        DrawNiceButton(btnStartX + btnW + gapBtn, 540, btnW, 56, L"重制游戏", RGB(190, 55, 45));
    }
    else {
        DrawNiceButton((menuW - 260) / 2, 540, 260, 56, L"开 始", RGB(190, 55, 45));
    }

    DrawNiceButton((menuW - 260) / 2, 620, 260, 50, L"退 出", RGB(55, 55, 65));
}

void RunMenu() {
    int needRedraw = 1;
    int menuW = 640, menuH = 720;
    if (enableBGM) PlayBGM();

    if (getwidth() != menuW || getheight() != menuH) {
        closegraph();
        initgraph(menuW, menuH);
        SetWindowText(GetHWnd(), L"五子棋 · 设置");
    }

    while (1) {
        if (needRedraw) { DrawMenu(); needRedraw = 0; }
        ExMessage msg;
        if (peekmessage(&msg, EM_MOUSE) && msg.message == WM_LBUTTONDOWN) {
            int x = msg.x, y = msg.y;
            int changed = 0;

            settextstyle(50, 0, L"微软雅黑");
            int titleW = textwidth(L"五子棋");
            int modeW = 160;
            int gap = 28;
            int totalW = titleW + gap + modeW;
            int startX = (menuW - totalW) / 2;
            int modeX1 = startX + titleW + gap;
            int modeX2 = modeX1 + modeW;

            if (!pausedGame && y >= 125 && y <= 169) {
                if (x >= 55 && x <= 195 && GRID != 15) { GRID = 15; changed = 1; }
                else if (x >= 215 && x <= 355 && GRID != 19) { GRID = 19; changed = 1; }
            }

            if (!dualMode) {
                if (y >= 210 && y <= 258) {
                    if (x >= 55 && x <= 195 && difficulty != 1) { difficulty = 1; changed = 1; }
                    else if (x >= 215 && x <= 355 && difficulty != 2) { difficulty = 2; changed = 1; }
                    else if (x >= 375 && x <= 515 && difficulty != 3) { difficulty = 3; changed = 1; }
                }
                if (y >= 315 && y <= 363) {
                    if (x >= 55 && x <= 195 && playerColor != STONE_BLACK) { playerColor = STONE_BLACK; changed = 1; }
                    else if (x >= 215 && x <= 355 && playerColor != STONE_WHITE) { playerColor = STONE_WHITE; changed = 1; }
                    else if (x >= 375 && x <= 515 && playerColor != 0) { playerColor = 0; changed = 1; }
                }
                if (difficulty == 3) {
                    if (x >= 495 && x <= 529 && y >= 263 && y <= 279) {
                        if (hardDepth < 20) hardDepth += 2;
                        changed = 1;
                    }
                    if (x >= 495 && x <= 529 && y >= 281 && y <= 297) {
                        if (hardDepth > 2) hardDepth -= 2;
                        changed = 1;
                    }
                }
            }
            if (!pausedGame && x >= 55 && x <= 95 && y >= 390 && y <= 430) {
                useForbidden = !useForbidden;
                changed = 1;
            }
            if (x >= 230 && x <= 270 && y >= 390 && y <= 430) {
                enableBGM = !enableBGM;
                if (enableBGM) PlayBGM();
                else StopBGM();
                changed = 1;
            }
            if (x >= 380 && x <= 420 && y >= 390 && y <= 430) {
                enableSFX = !enableSFX;
                changed = 1;
            }
            if (!pausedGame && y >= 450 && y <= 490) {
                for (int i = 0; i < 5; i++) {
                    int bx = 145 + i * 90;
                    if (x >= bx && x <= bx + 78 && timerLevel != i) {
                        timerLevel = i;
                        changed = 1;
                        break;
                    }
                }
            }
            if (!pausedGame && x >= modeX1 && x <= modeX2 && y >= 26 && y <= 80) {
                dualMode = !dualMode;
                changed = 1;
            }

            if (pausedGame) {
                int btnW = 175;
                int gapBtn = 55;
                int totalBtnW = btnW * 2 + gapBtn;
                int btnStartX = (menuW - totalBtnW) / 2;

                if (x >= btnStartX && x <= btnStartX + btnW && y >= 540 && y <= 596)
                    return;
                if (x >= btnStartX + btnW + gapBtn && x <= btnStartX + btnW * 2 + gapBtn && y >= 540 && y <= 596) {
                    pausedGame = 0;
                    needRedraw = 1;
                    continue;
                }
            }
            else {
                if (x >= (menuW - 260) / 2 && x <= (menuW - 260) / 2 + 260 && y >= 540 && y <= 596) {
                    if (playerColor == 0) playerColor = (rng() % 2 == 0) ? STONE_BLACK : STONE_WHITE;
                    aiColor = 3 - playerColor;
                    UpdateBoardSize();
                    closegraph();
                    initgraph(BOARD_PX, WIN_H);
                    SetWindowText(GetHWnd(), L"五子棋 · 对局");
                    return;
                }
            }

            if (x >= (menuW - 260) / 2 && x <= (menuW - 260) / 2 + 260 && y >= 620 && y <= 670) {
                StopBGM();
                closegraph();
                exit(0);
            }
            if (changed) needRedraw = 1;
        }
        Sleep(10);
    }
}

void UndoToPlayer() {
    if (history.size() < 2 || gameOver) return;
    auto ai = history.back(); history.pop_back(); board[ai.first][ai.second] = EMPTY; moveCount--;
    auto pl = history.back(); history.pop_back(); board[pl.first][pl.second] = EMPTY; moveCount--;
    if (!history.empty()) { lastR = history.back().first; lastC = history.back().second; }
    else lastR = lastC = -1;

    int playerMoves = 0;
    for (size_t i = 0; i < history.size(); i++) {
        if ((i % 2 == 0 && playerColor == STONE_BLACK) || (i % 2 == 1 && playerColor == STONE_WHITE))
            playerMoves++;
    }
    playerHasMoved = (playerMoves > 0);
    isPlayerTurn = 1;
    if (dualMode) currentTurn = (history.size() % 2 == 0) ? STONE_BLACK : STONE_WHITE;
    ResetPlayerTimer();
    RedrawBoard();
}

void RunGame() {
    if (!pausedGame) {
        memset(board, 0, sizeof(board));
        history.clear();
        lastR = lastC = -1;
        moveCount = 0;
        gameOver = 0;
        viewing = 0;
        playerHasMoved = 0;
        currentTurn = STONE_BLACK;
    }
    pausedGame = 0;
    hoverR = hoverC = -1;
    isPlayerTurn = 1;
    ResetPlayerTimer();
    RedrawBoard();

    if (!dualMode && playerColor == STONE_WHITE && moveCount == 0) {
        Sleep(400);
        DoAIMove();
    }

    ExMessage msg;
    int lastHoverTime = 0;
    while (1) {
        UpdateTimer();
        if (gameOver && remainTime <= 0) {
            const wchar_t* msgText = dualMode ?
                (currentTurn == STONE_BLACK ? L"黑棋超时，白棋获胜！" : L"白棋超时，黑棋获胜！") :
                (isPlayerTurn ? L"时间到，你输了！" : L"时间到，AI 输了！");
            MessageBox(GetHWnd(), msgText, L"游戏结束", MB_OK);
            RedrawBoard(1);
            continue;
        }

        if (peekmessage(&msg, EM_MOUSE)) {
            if (msg.message == WM_MOUSEMOVE && !gameOver) {
                int now = GetTickCount();
                if (now - lastHoverTime < 30) continue;
                lastHoverTime = now;

                int c = (msg.x - MARGIN + CELL / 2) / CELL;
                int r = (msg.y - MARGIN + CELL / 2) / CELL;
                if (r >= 0 && r < GRID && c >= 0 && c < GRID && board[r][c] == EMPTY) {
                    if (r != hoverR || c != hoverC) {
                        hoverR = r; hoverC = c;
                        RedrawBoard();
                    }
                }
                else if (hoverR != -1) {
                    hoverR = hoverC = -1;
                    RedrawBoard();
                }
            }
            if (msg.message == WM_LBUTTONDOWN) {
                int x = msg.x, y = msg.y;
                if (y >= BOARD_PX + 14 && y <= BOARD_PX + 56) {
                    if (x >= 35 && x <= 180) { UndoToPlayer(); continue; }
                    if (x >= BOARD_PX - 180 && x <= BOARD_PX - 35) {
                        if (!gameOver && playerHasMoved) pausedGame = 1;
                        closegraph();
                        initgraph(640, 720);
                        SetWindowText(GetHWnd(), L"五子棋 · 设置");
                        return;
                    }
                }
                if (gameOver) continue;

                int c = (x - MARGIN + CELL / 2) / CELL;
                int r = (y - MARGIN + CELL / 2) / CELL;
                if (r < 0 || r >= GRID || c < 0 || c >= GRID || board[r][c] != EMPTY) continue;

                int placeColor = dualMode ? currentTurn : playerColor;

                if (moveCount == 0 && placeColor == STONE_BLACK && (r != Center() || c != Center())) {
                    MessageBox(GetHWnd(), L"黑棋第一手必须下在天元！", L"提示", MB_OK);
                    continue;
                }

                board[r][c] = placeColor;
                history.push_back({ r, c });
                lastR = r; lastC = c;
                moveCount++;
                playerHasMoved = 1;
                hoverR = hoverC = -1;
                PlayDropSound();
                RedrawBoard();

                int result = JudgeAfterMove(r, c, placeColor);
                if (result != 0) {
                    ShowEndMessage(result, placeColor);
                    gameOver = 1; viewing = 1; RedrawBoard(1);
                    continue;
                }

                if (dualMode) {
                    currentTurn = 3 - currentTurn;
                    if (!HasLegalMove(currentTurn)) {
                        MessageBox(GetHWnd(), L"对方无合法着法，和棋！", L"游戏结束", MB_OK);
                        gameOver = 1; viewing = 1; RedrawBoard(1);
                        continue;
                    }
                    ResetPlayerTimer();
                    RedrawBoard();
                }
                else {
                    DoAIMove();
                }
            }
        }
        Sleep(5);
    }
}

int main() {
    GetExeDir();
    GRID = 15;
    UpdateBoardSize();
    initgraph(640, 720);
    SetWindowText(GetHWnd(), L"五子棋 · 设置");
    if (enableBGM) PlayBGM();
    while (1) {
        RunMenu();
        RunGame();
    }
    StopBGM();
    closegraph();
    return 0;
}
