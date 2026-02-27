#include "DxLib.h"
#include "support.h"
#include "character.h"
/*--初期化テンプレート--
setTitle("");
setName("");
setRarity("");
setWorkType("");
setBonus();
setSupport();
setInitUP();
*/


void Support::init(SupportID id)
{
	switch (id)
	{
	case SupportID::リオ:
		setTitle("[URAの覇者ポートフォ]");
		setName("リオ");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_CODING);
		setBonus(18,0,3,0,0);
		setSupport(0,0,0,0,35,25,2,30,25);
		setInitUP(30,25,10,10,20,15);
		setFavoriteRate(80);
		break;

	case SupportID::ソウタ:
		setTitle("[みんなのアニキ]");
		setName("ソウタ");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_CODING);
		setBonus(12, 0, 3, 0, 0);
		setSupport(0, 0, 0, 0, 20, 15, 1, 15, 10);
		setInitUP(20,15, 15, 5, 10, 5);
		setFavoriteRate(65);
		break;

	case SupportID::コウタ:
		setTitle("[想定外クリエイター]");
		setName("コウタ");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_STAMINA);
		setBonus(0, 14, 6, 0, 0);
		setSupport(0, 0, 0, 0, 18, 20, 1, 10, 15);
		setInitUP(25, 5, 20, 5, 15, 10);
		setFavoriteRate(60);
		break;

	case SupportID::トモスケ:
		setTitle("[ギルティリバイバー]");
		setName("トモスケ");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_CREATIVITY);
		setBonus(7, 0, 0, 0, 15);
		setSupport(0, 0, 0, 0, 22, 25, 1, 20, 20);
		setInitUP(20, 10, 5, 15, 10, 25);
		setFavoriteRate(55);
		setCreativityHeal(10);
		break;
			
	case SupportID::ホシサン:
		setTitle("[フリーダム星人]");
		setName("ホシサン");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_MOTIVATION);
		setBonus(3, 0, 3, 18, 0);
		setSupport(0,0,0,10,20,35,1,10,15);
		setInitUP(25, 0, 5, 5, 25, 10);
		setFavoriteRate(65);
		break;

	case SupportID::かねんご:
		setTitle("[リーダーシップ]");
		setName("かねんご");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_DESIGN);
		setBonus(2, 7, 14, 2, 2);
		setSupport(0, 0, 0, 0, 20, 25, 1, 15, 15);
		setInitUP(20, 5, 10, 25, 20, 5);
		setFavoriteRate(60);
		break;

	case SupportID::西沢先生:
		setTitle("[C言語の指導者]");
		setName("西沢先生");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_SENSEI);
		setBonus(0,0,10,10,0);
		setSupport(40, 35, 20, 30, 25, 25, 2, 20, 20);
		setInitUP(35, 20, 15, 10, 25, 10);
		setFavoriteRate(0);
		break;

	case SupportID::清先生:
		setTitle("[DxLibの指導者]");
		setName("清先生");
		setRarity(SP_Rarity::SSR);
		setWorkType(WorkType::WORK_SENSEI);
		setBonus(10, 0,0, 0, 10);
		setSupport(45, 30, 25, 35, 30, 20, 2, 15, 20);
		setInitUP(35, 25, 20, 20, 15, 5);
		setFavoriteRate(0);
		break;
	default:
		setTitle("[不明]");
		setName("Unknown");
		setRarity(SP_Rarity::Unknown);
		setWorkType(WorkType::WORK_NONE);
		setBonus(0, 0, 0, 0, 0);
		setSupport(0, 0, 0, 0, 0, 0, 0, 0, 0);
		setInitUP(0, 0, 0, 0, 0, 0);
		break;

	}
	//SSRカード一旦完成
}

void Support::RaritySET(SP_Rarity id, int x, int y)
{
	switch (id)
	{
	case SP_Rarity::SSR:
		DrawFormatString(x, y, GetColor(255, 255, 255), "SSR");
		break;
	case SP_Rarity::SR:
		DrawFormatString(x, y, GetColor(255, 255, 255), "SR");
		break;
	case SP_Rarity::R:
		DrawFormatString(x, y, GetColor(255, 255, 255), "R");
		break;
	default:
		break;
	}
}

void Support::DrawSupportCard(Support& s, int x, int y)
{
	DrawFormatString(x, y, GetColor(255, 255, 255),
		"%s", s.getTitle().c_str());

	DrawFormatString(x, y + 15, GetColor(255, 255, 255),
		"%s", s.getName().c_str());

	s.RaritySET(s.getRarity(), x, y + 30);
}

void Support::DrawSupportDetail(int x, int y)
{
	int white = GetColor(255, 255, 255);
	int title = GetColor(200, 200, 255);

	int line = 0;

	//==============================
	// 得意作業
	//==============================
	DrawString(x, y + line, "【得意作業】", title);
	line += 20;

	DrawFormatString(
		x + 20,
		y + line,
		white,
		"%s",
		WorkTypeToString(favoriteWork)
	);
	line += 35;

	//==============================
	// ボーナス
	//==============================
	line += 10;

	if (CodingBonus > 0)
		DrawFormatString(x + 20, y + line, white, "コーディング +%d", CodingBonus), line += 20;
	if (StaminaBonus > 0)
		DrawFormatString(x + 20, y + line, white, "スタミナ +%d", StaminaBonus), line += 20;
	if (DesignBonus > 0)
		DrawFormatString(x + 20, y + line, white, "デザイン +%d", DesignBonus), line += 20;
	if (MotivationBonus > 0)
		DrawFormatString(x + 20, y + line, white, "モチベーション +%d", MotivationBonus), line += 20;
	if (CreativityBonus > 0)
		DrawFormatString(x + 20, y + line, white, "発想 +%d", CreativityBonus), line += 20;

	line += 10;

	//==============================
	// サポート効果
	//==============================
	line += 10;

	if (event_heal > 0)
		DrawFormatString(x + 20, y + line, white, "イベント回復力 +%d%%", event_heal), line += 20;
	if (event_effect > 0)
		DrawFormatString(x + 20, y + line, white, "イベント効果 +%d%%", event_effect), line += 20;
	if (fail_rate_down > 0)
		DrawFormatString(x + 20, y + line, white, "失敗率 -%d%%", fail_rate_down), line += 20;
	if (hp_use_down > 0)
		DrawFormatString(x + 20, y + line, white, "体力消費 -%d%%", hp_use_down), line += 20;
	if (work_effect_UP > 0)
		DrawFormatString(x + 20, y + line, white, "作業効果 +%d%%", work_effect_UP), line += 20;
	if (condition_effect_UP > 0)
		DrawFormatString(x + 20, y + line, white, "やる気効果 +%d%%", condition_effect_UP), line += 20;

	//============================
	//得意率
	//============================

	if (favoriteRate>0)
	{
	line += 10;
		DrawFormatString(x + 20, y + line, white, "得意率 %d", favoriteRate), line += 20;
	}

	//===========================
	//発想力回復力UP
	//===========================

	if (creativity_heal>0)
	{
		line += 10;
		DrawFormatString(x + 20, y + line, white, "発想力回復力UP %d", creativity_heal), line += 20;
	}
}


std::string Support::getFavoriteWorkStr() const
{
	switch (favoriteWork)
	{
	case WorkType::WORK_CODING:       return "コーディング";
	case WorkType::WORK_STAMINA:       return "スタミナ";
	case WorkType::WORK_DESIGN:      return "デザイン力";
	case WorkType::WORK_MOTIVATION:   return "やる気";
	case WorkType::WORK_CREATIVITY:  return "発想";
	case WorkType::WORK_SENSEI:  return "先生";
	default:                return "なし";
	}
}

int Support::GetWorkTypeColor(WorkType type)
{
	{
		switch (type)
		{
		case WorkType::WORK_CODING:
			return GetColor(0, 0, 255);//青
			break;
		case WorkType::WORK_STAMINA:
			return GetColor(255, 95, 0);//オレンジ
			break;
		case WorkType::WORK_DESIGN:
			return GetColor(255, 255, 0);//黄色
			break;
		case WorkType::WORK_MOTIVATION:
			return GetColor(255, 110, 255);//ピンク
			break;
		case WorkType::WORK_CREATIVITY:
			return GetColor(0, 255, 0);//緑
			break;
		case WorkType::WORK_SENSEI:
			return GetColor(155, 0, 155);//紫
			break;
		case WorkType::WORK_NONE:
			return GetColor(255, 255, 255);//白
			break;
		default:
			break;
		}
	}
}



