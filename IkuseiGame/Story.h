#pragma once
#include <vector>
#include <string>

// 会話1行分
struct StoryLine
{
    const char* speaker; // nullptr = ナレーション
    const char* text;
};

// ストーリー再生関数
bool PlayStory(const StoryLine* story, int count);

// ★ ストーリーデータ宣言（extern重要）
extern const StoryLine URA_Story_1[];
extern const int URA_Story_1_Count;
