#include <string>
#include "DxLib.h"
#include "DrawString.h"

// 戻り値 true = 会話全文表示完了
bool DrawUmaStyleTalkWindow(
    const std::string& speaker,
    const std::string& text
)
{
    static int frame = 0;
    static int currentLen = 0;
    static std::string lastText = "";

    int winX1 = 40;
    int winY1 = 320;
    int winX2 = 580;
    int winY2 = 440;

    int nameX1 = winX1 + 20;
    int nameY1 = winY1 - 45;
    int nameX2 = nameX1 + 120;
    int nameY2 = winY1 - 5;

    if (lastText != text)
    {
        frame = 0;
        currentLen = 0;
        lastText = text;
    }

    // 文字送り
    if (currentLen < (int)text.length())
    {
        frame++;
        if (frame % 2 == 0) currentLen++;
    }

    // ===== ウィンドウ =====
    DrawBox(winX1, winY1, winX2, winY2, GetColor(30, 30, 30), TRUE);
    DrawBox(winX1, winY1, winX2, winY2, GetColor(255, 255, 255), FALSE);

    // 名前プレート
    DrawBox(nameX1, nameY1, nameX2, nameY2, GetColor(240, 200, 80), TRUE);
    DrawBox(nameX1, nameY1, nameX2, nameY2, GetColor(255, 255, 255), FALSE);
    DrawString(nameX1 + 20, nameY1 + 10, speaker.c_str(), GetColor(40, 40, 40));

    // 本文
    DrawString(
        winX1 + 30,
        winY1 + 30,
        text.substr(0, currentLen).c_str(),
        GetColor(255, 255, 255)
    );

    // ▼
    if (currentLen >= (int)text.length())
    {
        if ((GetNowCount() / 500) % 2 == 0)
            DrawString(winX2 - 40, winY2 - 30, "▼", GetColor(255, 255, 255));
    }

    return currentLen >= (int)text.length();
}

// 戻り値 true = ナレーション全文表示完了
bool DrawUmaStyleNarrationWindow(
    const std::string& text
)
{
    static int frame = 0;
    static int currentLen = 0;
    static std::string lastText = "";

    int winX1 = 60;
    int winY1 = 300;
    int winX2 = 560;
    int winY2 = 400;

    if (lastText != text)
    {
        frame = 0;
        currentLen = 0;
        lastText = text;
    }

    // 文字送り
    if (currentLen < (int)text.length())
    {
        frame++;
        if (frame % 2 == 0) currentLen++;
    }

    // ===== 吹き出し =====
    DrawBox(winX1, winY1, winX2, winY2, GetColor(50, 50, 50), TRUE);
    DrawBox(winX1, winY1, winX2, winY2, GetColor(200, 200, 200), FALSE);

    DrawString(
        winX1 + 25,
        winY1 + 25,
        text.substr(0, currentLen).c_str(),
        GetColor(230, 230, 230)
    );

    // ▼
    if (currentLen >= (int)text.length())
    {
        if ((GetNowCount() / 500) % 2 == 0)
            DrawString(winX2 - 40, winY2 - 30, "▼", GetColor(230, 230, 230));
    }

    return currentLen >= (int)text.length();
}
