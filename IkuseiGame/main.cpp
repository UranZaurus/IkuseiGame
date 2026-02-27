#include "DxLib.h"
#include "screen.h"
#include "Enum.h"
#include "character.h"
#include "support.h"
#include "Deck.h"
#include "DrawString.h"
#include "Event.h"
#include "Ikusei.h"

//==============================
// Box構造体
//==============================
struct Box {
    int x1, y1, x2, y2;
};

void DrawSelectedSupportList(
    Support* supports[],
    bool selectedSupport[],
    int supportCount,
    int x,
    int y
)
{
    const float SCALE = 0.9f;

    const int COLS = 2;                   // 横2列
    const int CARD_W = int(330*SCALE);    // カード横幅
    const int CARD_H = int(55*SCALE);     // カード高さ
    const int GAP_X = int(20*SCALE);      // 横の隙間
    const int GAP_Y = int(15*SCALE);      // 縦の隙間

    int slot = 0;

    for (int i = 0; i < supportCount; i++)
    {
        if (!selectedSupport[i]) continue;
        if (slot >= 6) break;

        Support* s = supports[i];

        //==============================
        // 列・行計算
        //==============================
        int col = slot % COLS;     // 0 or 1
        int row = slot / COLS;     // 0,1,2

        int drawX = x + col * (CARD_W + GAP_X);
        int drawY = y + row * (CARD_H + GAP_Y);

        //==============================
        // 得意作業カラー
        //==============================
        int workColor =
            Support::GetWorkTypeColor(
                s->getType()
            );

        //==============================
        // 背景
        //==============================
        DrawBox(
            drawX,
            drawY,
            drawX + CARD_W,
            drawY + CARD_H,
            GetColor(60, 60, 60),
            TRUE
        );

        //==============================
        // 左カラーバー（得意作業）
        //==============================
        DrawBox(
            drawX,
            drawY,
            drawX + 6,
            drawY + CARD_H,
            workColor,
            TRUE
        );

        //==============================
        // タイトル
        //==============================
        DrawFormatString(
            drawX + 12,
            drawY + 6,
            GetColor(255, 255, 255),
            "%s",
            s->getTitle().c_str()
        );

        //==============================
        // 名前
        //==============================
        DrawFormatString(
            drawX + 12,
            drawY + 26,
            GetColor(200, 200, 200),
            "%s",
            s->getName().c_str()
        );

        //==============================
        // 得意作業（色文字）
        //==============================
        DrawFormatString(
            drawX + 180,
            drawY + 26,
            workColor,
            "%s",
            s->getFavoriteWorkStr().c_str()
        );

        slot++;
    }

    //==============================
    // 未設定スロット
    //==============================
    for (; slot < 6; slot++)
    {
        int col = slot % COLS;
        int row = slot / COLS;

        int drawX = x + col * (CARD_W + GAP_X);
        int drawY = y + row * (CARD_H + GAP_Y);

        DrawBox(
            drawX,
            drawY,
            drawX + CARD_W,
            drawY + CARD_H,
            GetColor(40, 40, 40),
            TRUE
        );

        DrawString(
            drawX + 120,
            drawY + 18,
            "未設定",
            GetColor(120, 120, 120)
        );
    }
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    ChangeWindowMode(TRUE);
    if (DxLib_Init() == -1) return -1;
    SetDrawScreen(DX_SCREEN_BACK);
    SetWindowText("ここにタイトルを入力");

    AddFontResourceExA("WanpakuRuikaSeikyo-08.ttf", FR_PRIVATE, NULL);

    int fontHandle = CreateFontToHandle("わんぱくルイカ清音教漢-08", 20, 3, DX_FONTTYPE_ANTIALIASING);

    int TITLE_FONT = CreateFontToHandle(NULL, 50, 1, DX_FONTTYPE_EDGE);

    //==============================
    // デッキ
    //==============================
    Deck playerDeck;

    //==============================
    // 状態管理
    //==============================
    PAGE_ID page_id = PAGE_ID::MAIN;
    bool show = false;
    bool SelectButton = true;

    bool showCharaDetail = false;
    int  detailCharaIndex = -1;

    bool showSupportDetail = false;
    int  detailSupportIndex = -1;

    bool isSupportDetailOpen = false;
    int detailIndex = -1;


    //==============================
    // ボタン座標
    //==============================
    int bx1 = 240, by1 = 320, bx2 = 400, by2 = 360;

    //==============================
    // キャラ初期化
    //==============================
    Character ANIKI_G; ANIKI_G.init(CharaID::アニキ限定);
    Character KOUTA_G; KOUTA_G.init(CharaID::コウタ限定);

    Character* charas[] = { &ANIKI_G, &KOUTA_G };
    const int CHARA_COUNT = 2;

    Box charaBoxes[CHARA_COUNT] = {
        {50, 50, 300, 160},
        {330,50, 580, 160}
    };




    //==============================
    // サポカ初期化
    //==============================
    Support RIO;        RIO.init(SupportID::リオ);
    Support NISHIZAWA;  NISHIZAWA.init(SupportID::西沢先生);
    Support KIYO;       KIYO.init(SupportID::清先生);
    Support ANIKI;      ANIKI.init(SupportID::ソウタ);
    Support KOUTA;      KOUTA.init(SupportID::コウタ);
    Support TOMOSUKE;   TOMOSUKE.init(SupportID::トモスケ);
    Support HOSHI;      HOSHI.init(SupportID::ホシサン);
    Support KANEGON;    KANEGON.init(SupportID::かねんご);

    Support* supports[] = {
        &RIO,&NISHIZAWA,&KIYO,&ANIKI,
        &KOUTA,&TOMOSUKE,&HOSHI,&KANEGON
    };
    const int SUPPORT_COUNT = 8;

    Box supportBoxes[SUPPORT_COUNT] = {
        {15,20,300,90}, {305,20,605,90},
        {15,95,300,155},{305,95,605,155},
        {15,160,300,220},{305,160,605,220},
        {15,225,300,285},{305,225,605,285}
    };

    int selectedCharaIndex = -1;   // デッキに編成したキャラ

    int selectedSupportCount = 0;
    bool selectedSupport[SUPPORT_COUNT] = { false };
    //==============================
    // メインループ
    //==============================
    while (ProcessMessage() == 0)
    {
        ClearDrawScreen();
        Mouse();

        //==============================
        // MAIN
        //==============================
        if (page_id == PAGE_ID::MAIN)
        {
            DrawStringToHandle(65, 120,
                "ここにタイトルを入力",
                GetColor(255, 255, 255),
                TITLE_FONT);
        }

     //==============================
     // メインボタン（育成中は非表示）
    //==============================
        if (page_id != PAGE_ID::IKUSEI &&
            page_id != PAGE_ID::URA_STORY_1)
        {
            DrawBox(bx1, by1, bx2, by2, GetColor(255, 255, 255), TRUE);
            DrawBox(bx1, by1 + 50, bx2, by2 + 50, GetColor(255, 255, 255), TRUE);

    // 上ボタン（進む）
    if (page_id == PAGE_ID::MAIN)
    {
        DrawString(bx1 + 10, by1 + 10, "キャラクター選択", GetColor(0, 0, 0));
        if (mouseClick && IsMouseIn(bx1, by1, bx2, by2))
        {
            page_id = PAGE_ID::CHARA;
            show = true;
        }
    }
  else if (page_id == PAGE_ID::CHARA)
{
    DrawString(bx1 + 35, by1 + 10, "サポカ選択", GetColor(0, 0, 0));
    if (mouseClick && IsMouseIn(bx1, by1, bx2, by2))
    {
        if (selectedCharaIndex != -1)
        {
            page_id = PAGE_ID::SUPPORT;
        }
    }
}

    else if (page_id == PAGE_ID::SUPPORT)
    {
        DrawString(bx1 + 35, by1 + 10, "デッキ編成", GetColor(0, 0, 0));
        if (mouseClick && IsMouseIn(bx1, by1, bx2, by2))
        {
            page_id = PAGE_ID::DECK;
        }
    }
    else if (page_id == PAGE_ID::DECK)
    {
        DrawString(bx1 + 55, by1 + 10, "完了", GetColor(0, 0, 0));
        if (mouseClick && IsMouseIn(bx1, by1, bx2, by2))
        {
            if (selectedSupportCount == 6)
            {
                page_id = PAGE_ID::IKUSEISTART;
            }
        }
    }
    else if (page_id == PAGE_ID::IKUSEISTART)
    {
        DrawString(bx1 + 60, by1 + 10, "開始", GetColor(0, 0, 0));
        if (mouseClick && IsMouseIn(bx1, by1, bx2, by2))
        {
            page_id = PAGE_ID::URA_STORY_1;
        }
    }
    else
    {

    }

    if (page_id==PAGE_ID::MAIN||page_id==PAGE_ID::CHARA||page_id==PAGE_ID::SUPPORT||page_id==PAGE_ID::DECK||page_id==PAGE_ID::IKUSEISTART)
    {
    // 下ボタン（戻る／終了）
    DrawString(
        bx1 + 60, by1 + 60,
        page_id == PAGE_ID::MAIN ? "終了" : "戻る",
        GetColor(0, 0, 0)
    );
    }
    else
    {

    }

    if (mouseClick && IsMouseIn(bx1, by1 + 50, bx2, by2 + 50))
    {
        if (page_id == PAGE_ID::MAIN) break;
        else if (page_id == PAGE_ID::DECK) page_id = PAGE_ID::SUPPORT;
        else if (page_id == PAGE_ID::SUPPORT) page_id = PAGE_ID::CHARA;
        else if (page_id == PAGE_ID::IKUSEISTART) page_id = PAGE_ID::SUPPORT;
        else if (page_id == PAGE_ID::URA_STORY_1) page_id = PAGE_ID::IKUSEISTART;
        else
        {
            page_id = PAGE_ID::MAIN;
            show = false;
        }
    }
}



        //==============================
        // キャラ一覧
        //==============================
        if (show && page_id == PAGE_ID::CHARA && !showCharaDetail)
        {
            for (int i = 0; i < CHARA_COUNT; i++)
            {
                Box b = charaBoxes[i];
                bool hover = IsMouseIn(b.x1, b.y1, b.x2, b.y2);
                bool selected = (i == selectedCharaIndex);

                // 背景色
                int boxColor;
                if (selected)
                    boxColor = GetColor(80, 120, 255);
                else if (hover)
                    boxColor = GetColor(110, 110, 110);
                else
                    boxColor = GetColor(80, 80, 80);

                DrawBox(b.x1, b.y1, b.x2, b.y2, boxColor, TRUE);

                DrawFormatString(b.x1 + 10, b.y1 + 10,
                    GetColor(255, 255, 255),
                    "%s", charas[i]->getTitle().c_str());

                DrawFormatString(b.x1 + 10, b.y1 + 30,
                    GetColor(255, 255, 255),
                    "%s", charas[i]->getName().c_str());

                charas[i]->RaritySET(charas[i]->getRarity(), b.x1 + 10, b.y1 + 50);

                // キャラをデッキにセット
                if (mouseClick && hover)
                {
                    selectedCharaIndex = i;
                    playerDeck.SetCharacter(charas[i]);
                }

                // 詳細ボタン
                DrawBox(b.x2 - 65, b.y2 - 25, b.x2 - 5, b.y2 - 5,
                    GetColor(200, 200, 200), TRUE);
                DrawString(b.x2 - 52, b.y2 - 22, "詳細", GetColor(0, 0, 0));

                if (mouseClick && IsMouseIn(b.x2 - 65, b.y2 - 25, b.x2 - 5, b.y2 - 5))
                {
                    showCharaDetail = true;
                    detailCharaIndex = i;
                }
            }
        }



        //==============================
        // キャラ詳細
        //==============================
        if (showCharaDetail)
        {
            Character* c = charas[detailCharaIndex];

            DrawBox(80, 60, 560, 360, GetColor(40, 40, 40), TRUE);
            DrawBox(80, 60, 560, 360, GetColor(255, 255, 255), FALSE);

            DrawFormatString(100, 90, GetColor(255, 255, 255),
                "%s  %s", c->getTitle().c_str(), c->getName().c_str());

            c->RaritySET(c->getRarity(), 100, 120);

            // ★ キャラ詳細ステータス表示
            c->DrawCharacterDetail(100, 160);

            DrawBox(430, 320, 540, 350, GetColor(200, 200, 200), TRUE);
            DrawString(455, 325, "閉じる", GetColor(0, 0, 0));

            if (mouseClick && IsMouseIn(430, 320, 540, 350))
                showCharaDetail = false;
        }


        //==============================
        // サポカ一覧
        //==============================
        if (show && page_id == PAGE_ID::SUPPORT && !showSupportDetail)
        {
            for (int i = 0; i < SUPPORT_COUNT; i++)
            {
                Box b = supportBoxes[i];
                bool hover = IsMouseIn(b.x1, b.y1, b.x2, b.y2);
                bool selected = selectedSupport[i];

                // ----------------------
                // ベースBOX色
                // ----------------------
                int boxColor;
                if (selected)      boxColor = GetColor(80, 120, 255);
                else if (hover)    boxColor = GetColor(110, 110, 110);
                else               boxColor = GetColor(80, 80, 80);

                // ----------------------
                // 得意作業カラー
                // ----------------------
                int typeColor =
                    supports[i]->GetWorkTypeColor(
                        supports[i]->getType()
                    );

                // ----------------------
                // サポカBOX描画
                // ----------------------
                DrawBox(b.x1, b.y1, b.x2, b.y2, boxColor, TRUE);

                // ★ 得意作業カラーのアクセントライン
                DrawBox(b.x1, b.y1, b.x2, b.y1 + 5, typeColor, TRUE);

                // サポカ本体
                supports[i]->DrawSupportCard(*supports[i], b.x1 + 10, b.y1 + 10);

                // ----------------------
                // 詳細ボタン
                // ----------------------
                int detailX1 = b.x2 - 65;
                int detailY1 = b.y2 - 25;
                int detailX2 = b.x2 - 5;
                int detailY2 = b.y2 - 5;

                DrawBox(detailX1, detailY1, detailX2, detailY2,
                    GetColor(200, 200, 200), TRUE);
                DrawString(detailX1 + 13, detailY1 + 3,
                    "詳細", GetColor(0, 0, 0));

                // ----------------------
                // マウス操作
                // ----------------------
                if (mouseClick)
                {
                    if (IsMouseIn(detailX1, detailY1, detailX2, detailY2))
                    {
                        showSupportDetail = true;
                        detailSupportIndex = i;
                    }
                    else if (hover)
                    {
                        if (!selected && selectedSupportCount < 6)
                        {
                            selectedSupport[i] = true;
                            selectedSupportCount++;
                            playerDeck.AddSupport(supports[i]);
                        }
                        else if (selected)
                        {
                            selectedSupport[i] = false;
                            selectedSupportCount--;
                        }
                    }
                }
            }

            DrawFormatString(20, 300, GetColor(255, 255, 255),
                "選択中：%d / 6", selectedSupportCount);
        }


        //==============================
        // サポカ詳細ウィンドウ
        //==============================
        if (showSupportDetail && detailSupportIndex >= 0)
        {
            Support* s = supports[detailSupportIndex];

            int typeColor = Support::GetWorkTypeColor(s->getType());

            // 背景（モーダル）
            DrawBox(60, 40, 620, 420, GetColor(30, 30, 30), TRUE);

            // ★ 枠を得意作業カラーに
            DrawBox(60, 40, 620, 420, typeColor, FALSE);

            // ----------------------
            // タイトル（得意作業色）
            // ----------------------
            DrawFormatString(91, 71, GetColor(0, 0, 0),
                "%s", s->getName().c_str()); // 影
            DrawFormatString(90, 70, typeColor,
                "%s", s->getName().c_str());
              
            // レアリティ
            s->RaritySET(s->getRarity(), 90, 100);

            // 詳細ステータス
            s->DrawSupportDetail(90, 140);

            // ----------------------
            // 閉じるボタン
            // ----------------------
            DrawBox(480, 330, 600, 365, GetColor(200, 200, 200), TRUE);
            DrawString(515, 338, "閉じる", GetColor(0, 0, 0));

            if (mouseClick && IsMouseIn(480, 330, 600, 365))
            {
                showSupportDetail = false;
                detailSupportIndex = -1;
            }
        }



        //==============================
        // デッキ編成画面
        //==============================
        if (show && page_id == PAGE_ID::DECK)
        {
            DrawSelectedSupportList(
                supports,
                selectedSupport,
                SUPPORT_COUNT,
                10,
                40
            );
        }
        //=============================
        //育成開始
        //=============================
        if (show && page_id == PAGE_ID::IKUSEISTART)
        {
            DrawBox(210, 150, 430, 300, GetColor(60, 60, 60), TRUE);
            DrawString(230, 170, "育成シナリオ\nURA開校！",GetColor(255, 255, 255), TRUE);
        }
        //============================
        //育成
        //============================
        if (show&&page_id==PAGE_ID::URA_STORY_1)
        {
           page_id= DrawURAStory_1st();
        }
        if (show&&page_id==PAGE_ID::HONIKUSEI)
        {
            
        }
        ScreenFlip();
    }

    DeleteFontToHandle(TITLE_FONT);
    DxLib_End();
    return 0;
}
