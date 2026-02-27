#pragma once
#include<string>
#include"Enum.h"

using namespace std;

class Character
{
private:
	string title;			//二つ名
	string name;			//キャラ名
	CH_Rarity rarity;		//レアリティ
	/*基本能力*/
	int coding;			//コーディング力
	int stamina;		//スタミナ
	int design;			//デザイン力
	int motivation;		//モチベーション
	int creativity;		//発想力
	int hp;				//体力
	int maxhp;			//最大体力
public:
	Character() = default;
	void init(CharaID id);
	void RaritySET(CH_Rarity id,int x,int y);

	void setTitle(const string& title) { this->title = title; }		//二つ名決め
	void setName(string name) { this->name = name; }			//名前決め
	void setRarity(CH_Rarity rarity) { this->rarity = rarity; }	//レアリティ決め
	void setAbility(int coding, int stamina, int design, int motivation, int creativity, int hp, int maxhp);//基本能力決め
	void DrawCharacterDetail(int x, int y);

	const string& getTitle() const{ return title; }
	const string& getName()const { return name; }
	CH_Rarity getRarity()const{ return rarity; }
	const int& getCoding()const { return coding; }
	const int& getStamina()const { return stamina; }
	const int& getDesign()const { return design; }
	const int& getMotivation()const { return motivation; }
	const int& getCreativity()const { return creativity; }
	const int& getHP()const { return hp; }
	const int& getMaxHP()const { return maxhp; }
};