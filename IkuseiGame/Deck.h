#pragma once
#include "DxLib.h"
#include "character.h"
#include "support.h"

class Deck
{
private:
    Character* chara = nullptr;
    Support* supports[6] = { nullptr };
    int supportCount = 0;

public:
    // キャラ設定
    void SetCharacter(Character* c)
    {
        chara = c;
    }

    // サポカ追加（6枚まで）
    bool AddSupport(Support* s)
    {
        if (supportCount >= 6) return false;

        supports[supportCount++] = s;
        return true;
    }

    void DrawCharacterSlot(int x, int y)
    {
        DrawBox(x, y, x + 300, y + 60, GetColor(80,80,80), TRUE);
        if (chara)
        {
            DrawFormatString(x + 10, y + 20, GetColor(255,255,255),
                "キャラ：%s", chara->getName().c_str());
        }
        else
        {
            DrawString(x + 10, y + 20, "キャラ未選択", GetColor(200,200,200));
        }
    }

    void DrawSupportSlots(int x, int y)
    {
        for (int i = 0; i < 6; i++)
        {
            int sy = y + i * 45;
            DrawBox(x, sy, x + 300, sy + 40, GetColor(60,60,60), TRUE);

            if (supports[i])
            {
                DrawFormatString(x + 10, sy + 12, GetColor(255,255,255),
                    "サポ%d：%s", i + 1, supports[i]->getName().c_str());
            }
            else
            {
                DrawFormatString(x + 10, sy + 12, GetColor(150,150,150),
                    "サポ%d：未設定", i + 1);
            }
        }
    }
};
