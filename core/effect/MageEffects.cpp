// MageEffects.cpp

#include <vector>
#include <deque>
#include <random>

#include "effect/EffectFunctions.h"
#include "entity/Character.h"
#include "player/Mage.h"
#include "utils/Random.h"

namespace game::core::effect {

// 触发指定元素印记的一次释放效果。
// 1. LIGHTNING：对随机存活敌人造成8点伤害。
//    每次释放时重新筛选存活目标，若无存活敌人则跳过伤害。
// 2. FROST：为 source 增加5点护盾。
static void releaseMark(Character& source, const std::vector<Character*>& target, MarkType markType){
    if(markType == MarkType::LIGHTNING)
    {
        std::vector<Character*> aliveTargets;
        for(Character* character : target)
        {
            if(character != nullptr && character->isAlive())
            {
                aliveTargets.push_back(character);
            }
        }
        if(aliveTargets.empty())
        {
            return;
        }
        // REVIEW: 统一使用 random::engine 和 std::uniform_int_distribution 选择随机目标。
        std::uniform_int_distribution<int> distribution(0, static_cast<int>(aliveTargets.size()) - 1);
        int index = distribution(random::engine);
        aliveTargets[index]->applyDamage(8);
    }
    else if(markType == MarkType::FROST)
    {
        source.applyBlock(5);
    }
}

// 为 source 生成 value 个闪电印记。
// 1. 使用 dynamic_cast<Mage*>(&source) 获取魔法师对象。
// 2. 循环调用 generateMark(MarkType::LIGHTNING)，共 value 次。
// 3. 若返回值非空，则调用 releaseMark() 释放被溢出的印记
void generate_lightning(Character& source, const std::vector<Character*>& target, int value){
    Mage* mage = dynamic_cast<Mage*>(&source);
    if(mage == nullptr)
    {
        return;
    }
    for(int i = 0; i < value; i++)
    {
        auto oldMark = mage->generateMark(MarkType::LIGHTNING);
        if(oldMark.has_value())
        {
            releaseMark(source, target, oldMark.value());
        }
    }
}

// 为 source 生成 value 个冰霜印记。
// 1. 使用 dynamic_cast<Mage*>(&source) 获取魔法师对象。
// 2. 循环调用 generateMark(MarkType::FROST)，共 value 次。
// 3. 若返回值非空，则调用 releaseMark() 释放被溢出的印记。
void generate_frost(Character& source, const std::vector<Character*>& target, int value){
    Mage* mage = dynamic_cast<Mage*>(&source);
    if(mage == nullptr)
    {
        return;
    }
    for(int i = 0; i < value; i++)
    {
        auto oldMark = mage->generateMark(MarkType::FROST);
        if(oldMark.has_value())
        {
            releaseMark(source, target, oldMark.value());
        }
    }
}

// 将 source 持有的最旧印记释放 value 次。
// 1. 使用 dynamic_cast<Mage*>(&source) 获取魔法师对象。
// 2. 调用 popMark() 获取并移除最旧的印记。
// 3. 若返回值为空，则直接结束。
// 4. 对返回的印记类型调用 releaseMark()，共 value 次。
// 注意：只移除一个印记，每次释放独立选择随机攻击目标。
void evoke_mark(Character& source, const std::vector<Character*>& target, int value){
    Mage* mage = dynamic_cast<Mage*>(&source);
    if(mage == nullptr)
    {
        return;
    }
    auto oldMark = mage->popMark();
    if(!oldMark.has_value())
    {
        return;
    }
    for(int i = 0; i < value; i++)
    {
        releaseMark(source, target, oldMark.value());
    }
}

// 为 target 中的所有存活魔法师增加 value 层静电释放。
// 使用 dynamic_cast<Mage*>() 获取魔法师对象，
// 转换成功后调用 applyStaticDischarge(value)。
void static_discharge(Character&, const std::vector<Character*>& target, int value){
    for(Character* character : target)
    {
        Mage* mage = dynamic_cast<Mage*>(character);
        if(mage!=nullptr && mage->isAlive())
        {
            mage->applyStaticDischarge(value);
        }
    }
}

// 触发指定元素印记的一次被动效果。
// LIGHTNING: 对随机存活敌人造成3点伤害。
// FROST: 调用 source.applyBlock(2)。
// 本函数不修改印记队列。
static void triggerMark(Character& source, const std::vector<Character*>& target, MarkType type) {
    if(type == MarkType::LIGHTNING)
    {
        std::vector<Character*> aliveTargets;
        for(Character* character : target)
        {
            if(character != nullptr && character->isAlive())
            {
                aliveTargets.push_back(character);
            }
        }
        if(aliveTargets.empty())
        {
            return;
        }
        // REVIEW: 统一使用 random::engine 和 std::uniform_int_distribution 选择随机目标。
        std::uniform_int_distribution<int> distribution(0, static_cast<int>(aliveTargets.size()) - 1);
        int index = distribution(random::engine);
        aliveTargets[index]->applyDamage(3);
    }
    else if(type == MarkType::FROST)
    {
        source.applyBlock(2);
    }
}

// 将 source 持有的全部元素印记的被动效果触发 value 次。
// 1. 使用 dynamic_cast<Mage*>(&source) 获取魔法师对象。
// 2. 调用 getMarks() 获取当前印记队列。
// 3. 重复 value 次遍历印记队列，调用 triggerMark()。
// 每次闪电印记触发时独立选择随机存活敌人，若无存活敌人则跳过伤害，不移除任何印记。
void trigger_all_marks(Character& source, const std::vector<Character*>& target, int value){
    Mage* mage = dynamic_cast<Mage*>(&source);
    if(mage == nullptr)
    {
        return;
    }
    const std::deque<MarkType>& marks = mage->getMarks();
    for(int i = 0; i < value; i++)
    {
        for(MarkType mark : marks)
        {
            triggerMark(source, target, mark);
        }
    }
}

} // namespace game::core::effect