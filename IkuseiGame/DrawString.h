#pragma once
#include <string>
#include "DxLib.h"
// 文字送り表示関数
// 戻り値：true = 表示完了 / false = 表示中
bool DrawUmaStyleTalkWindow(
    const std::string& speaker,
    const std::string& text
);

bool DrawUmaStyleNarrationWindow(
    const std::string& text
);

// 左クリックが「押された瞬間」だけ true
bool IsClickTrigger();

