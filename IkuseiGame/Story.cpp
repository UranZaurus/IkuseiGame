#include "Story.h"
#include "DxLib.h"
#include "DrawString.h"
    /*{nullptr,""}*/
//==============================
// ストーリー内容定義
//==============================
const StoryLine URA_Story_1[] =
{
    {nullptr,"ここは「高崎情報ITクリエイター専門学校」──"},
    {nullptr,"ゲームプログラマーやゲームプランナーを目指す若者たちが"},
    {nullptr,"夢を追い、日々努力を重ねる場所。" },
    {nullptr,"教室の中、パソコンに向かう生徒たち。"},
    {nullptr,"仲間と励まし合い、時にはぶつかり合いながら"},
    {nullptr,"少しずつ、自分の力を伸ばしていく。"},
    {nullptr,"そして、今日も君は先生として教室に立つ──。"},
    {nullptr,"まだまだ未熟な彼らの才能を伸ばし、\n導き、見守る立場として。"},
    {nullptr,"「よし、今日もみんなの成長を見届けよう」 "},
    {nullptr,"君の言葉と指導が、彼らの未来を形作る。"},
    {nullptr,"教えたスキル、経験、アイデアが積み重なり、\nやがて形になる──。"},
    {nullptr,"それは最終目標、\n「URA」-Ultimate Rising Arena-で証明されるのだ。"},
    {nullptr,"誰が最高の作品を作り、クラスの頂点に立つのか──。"},
    {nullptr,"君の指導が、生徒たちの運命を左右する。"},
    {nullptr,"ここから始まるのは、ただの学びの日々ではない。"},
    {nullptr,"一人一人の可能性を育て、夢を現実に変える、"},
    {nullptr,"君だけの物語"},
};

const int URA_Story_1_Count = sizeof(URA_Story_1) / sizeof(StoryLine);

//==============================
// ストーリー再生
//==============================
bool PlayStory(const StoryLine* story, int count)
{

    static int index = 0;

    int button, x, y;
    bool clicked =
        (GetMouseInputLog(&button, &x, &y) == 0) &&
        (button & MOUSE_INPUT_LEFT);

    const StoryLine& line = story[index];

    bool finished = false;

    if (line.speaker == nullptr)
    {
        finished = DrawUmaStyleNarrationWindow(line.text);
    }
    else
    {
        finished = DrawUmaStyleTalkWindow(line.speaker, line.text);
    }

    if (finished && clicked)
    {
        index++;
        if (index >= count)
        {
            index = 0; // 次回用リセット
            return true;
        }
    }

    return false;
}
