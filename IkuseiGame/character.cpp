#include"DxLib.h"
#include"character.h"

/*--初期テンプレート--
setTitle("");
setName("");
setRarity("");
setAbility();
*/

void Character::init(CharaID id)
{
	switch (id)
	{
	case CharaID::アニキ限定:
		setTitle("【プログラミングのアニキ】");		
		setName("ソウタ");		
		setRarity(CH_Rarity::星3);
		setAbility(300, 90, 90, 120, 100, 100,100);
		break;
	case CharaID::コウタ限定:
		setTitle("【鋼のクリエイター】");
		setName("コウタ");
		setRarity(CH_Rarity::星3);
		setAbility(180, 160, 130, 100, 130, 100,100);
		break;
	
	default:
		// 不正なnumが来たとき用
		setTitle("【不明】");
		setName("Unknown");
		setRarity(CH_Rarity::Unknown);
		setAbility(0, 0, 0, 0, 0, 1, 1);
		break;
}
}

void Character::RaritySET(CH_Rarity id,int x,int y)
{
	switch (id)
	{
	case CH_Rarity::星3:
		DrawFormatString(x, y, GetColor(255, 255, 255), "★★★");
		break;
	case CH_Rarity::星2:
		DrawFormatString(x, y, GetColor(255, 255, 255), "★★");
		break;
	case CH_Rarity::星1:
		DrawFormatString(x, y, GetColor(255, 255, 255), "★");
		break;
	default:
		break;
	}
}

void Character::DrawCharacterDetail(int x, int y)
{
	int yy = y;

	DrawString(x, yy, "【基本ステータス】", GetColor(255, 220, 180));
	yy += 25;

	DrawFormatString(x + 20, yy, GetColor(255, 255, 255),
		"コーディング力 : %d", coding);
	yy += 20;

	DrawFormatString(x + 20, yy, GetColor(255, 255, 255),
		"スタミナ       : %d", stamina);
	yy += 20;

	DrawFormatString(x + 20, yy, GetColor(255, 255, 255),
		"デザイン力     : %d", design);
	yy += 20;

	DrawFormatString(x + 20, yy, GetColor(255, 255, 255),
		"モチベーション : %d", motivation);
	yy += 20;

	DrawFormatString(x + 20, yy, GetColor(255, 255, 255),
		"発想力         : %d", creativity);
	yy += 25;

	DrawFormatString(x + 20, yy, GetColor(180, 255, 180),
		"体力 : %d / %d", hp, maxhp);
}

void Character::setAbility(
	int coding,
	int stamina,
	int design,
	int motivation,
	int creativity,
	int hp,
	int maxhp
)
{
	this->coding = coding;
	this->stamina = stamina;
	this->design = design;
	this->motivation = motivation;
	this->creativity = creativity;
	this->maxhp = maxhp;
	this->hp = (hp > maxhp) ? maxhp : hp;
}
