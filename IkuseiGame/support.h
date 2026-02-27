#pragma once
#include "Enum.h"
#include <string>

using namespace std;

class Support
{
private:
    string title;
    string name;
    SP_Rarity rarity;
    WorkType favoriteWork;

    // ---- ボーナス ----
    int CodingBonus = 0;
    int StaminaBonus = 0;
    int DesignBonus = 0;
    int MotivationBonus = 0;
    int CreativityBonus = 0;

    // ---- サポート効果 ----
    int init_bond = 0;
    int event_heal = 0;
    int event_effect = 0;
    int fail_rate_down = 0;
    int hp_use_down = 0;
    int work_effect_UP = 0;
    int condition_effect_UP = 0;
    int initCoding_UP = 0;
    int initStamina_UP = 0;
    int initDesign_UP = 0;
    int initMotivation_UP = 0;
    int initCreativity_UP = 0;
    int skill_Pt_Bonus = 0;
    int presentation_Bonus = 0;
    int followers_Bonus = 0;
    int favoriteRate = 0;
    int creativity_heal = 0;

public:
    Support() = default;

    void init(SupportID id);

    void RaritySET(SP_Rarity id, int x, int y);

    void DrawSupportCard(Support& s, int x, int y);

    void DrawSupportDetail(int x, int y);

    // ---- setter ----
    void setTitle(const string& title) { this->title = title; }
    void setName(const string& name) { this->name = name; }
    void setRarity(SP_Rarity rarity) { this->rarity = rarity; }
    void setWorkType(const WorkType& favoriteWork) { this->favoriteWork = favoriteWork; }

    void setBonus(int c, int s, int d, int m, int cr)
    {
        CodingBonus = c;
        StaminaBonus = s;
        DesignBonus = d;
        MotivationBonus = m;
        CreativityBonus = cr;
    }

    void setSupport(int e_heal, int e_effect, int fail, int hp_down,
        int work, int condition, int skill, int present, int follower)
    {
        event_heal = e_heal;
        event_effect = e_effect;
        fail_rate_down = fail;
        hp_use_down = hp_down;
        work_effect_UP = work;
        condition_effect_UP = condition;
        skill_Pt_Bonus = skill;
        presentation_Bonus = present;
        followers_Bonus = follower;
    }

    void setInitUP(int bond, int c, int s, int d, int m, int cr)
    {
        init_bond = bond;
        initCoding_UP = c;
        initStamina_UP = s;
        initDesign_UP = d;
        initMotivation_UP = m;
        initCreativity_UP = cr;
    }

    void setFavoriteRate(int rate)
    {
        favoriteRate = rate;
    }

    void setCreativityHeal(int heal)
    {
        creativity_heal = heal;
    }

    // ---- getter ----
    const string& getTitle() const { return title; }
    const string& getName() const { return name; }
    SP_Rarity getRarity() const { return rarity; }
    WorkType getType()const { return favoriteWork; }

    std::string getFavoriteWorkStr() const;

    static int GetWorkTypeColor(WorkType type);



    int getCodingBonus() const { return CodingBonus; }
    int getStaminaBonus() const { return StaminaBonus; }
    int getDesignBonus() const { return DesignBonus; }
    int getMotivationBonus() const { return MotivationBonus; }
    int getCreativityBonus() const { return CreativityBonus; }

    int getEventHeal() const { return event_heal; }
    int getEventEffect() const { return event_effect; }
    int getFailRateDown() const { return fail_rate_down; }
    int getHpUseDown() const { return hp_use_down; }
    int getWorkEffectUP() const { return work_effect_UP; }
    int getConditionEffectUP() const { return condition_effect_UP; }
    int getSkillPtBonus() const { return skill_Pt_Bonus; }
    int getPresentationBonus() const { return presentation_Bonus; }
    int getFollowersBonus() const { return followers_Bonus; }
};
