#pragma once

enum class CharaID
{
	アニキ限定,
	コウタ限定,
	MAX
};

enum class CH_Rarity
{
	星1,
	星2,
	星3,
	Unknown	//不明になったらのやつ
};


enum class SupportID
{
	リオ,
	ソウタ,
	コウタ,
	トモスケ,
	ホシサン,
	かねんご,
	西沢先生,
	清先生,
	MAX
};

enum class SP_Rarity
{
	R,
	SR,
	SSR,
	Unknown//不明になったらのやつ
};

enum class PAGE_ID
{
	MAIN,
	CHARA,
	SUPPORT,
	DECK,
	IKUSEISTART,
	IKUSEI,
	URA_STORY_1,
	HONIKUSEI,
	MAX
};

enum class CHARA_P_ID
{
	SOUTA,
	KOUTA,
	MAX
};

enum class SUPPORT_P_ID
{
	RIO,
	SOITA,
	KOUTA,
	TOMOSUKE,
	HO43,
	KANENGO,
	NISHIZAWA,
	KIYO,
	MAX
};

enum class WorkType
{
	WORK_CODING,
	WORK_STAMINA,
	WORK_DESIGN,
	WORK_MOTIVATION,
	WORK_CREATIVITY,
	WORK_SENSEI,
	WORK_NONE
};


inline const char* WorkTypeToString(WorkType type)
{
	switch (type)
	{
	case WorkType::WORK_CODING:       return "コーディング";
	case WorkType::WORK_DESIGN:       return "デザイン";
	case WorkType::WORK_STAMINA:      return "スタミナ";
	case WorkType::WORK_CREATIVITY:   return "発想力";
	case WorkType::WORK_MOTIVATION:   return "やる気";
	case WorkType::WORK_SENSEI:		  return"先生";
	default:                return "不明";
	}
}

