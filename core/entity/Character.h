// Character.h

#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

namespace game::core {
class Character {
private:
    int id;
    std::string name;
    std::string chineseName;
    std::string asset;
    int maxHP;
    int currentHP;
    int strength = 0;
    int weak = 0;
    int poison = 0;
    int vulnerable = 0;
    int block = 0;

protected:
    Character(
        int id,
        std::string name,
        std::string chineseName,
        std::string asset,
        int maxHP
    ) : id(id), name(name), chineseName(chineseName), asset(asset), maxHP(maxHP), currentHP(maxHP) {
    }

public:
    virtual ~Character() = default;         // 定义默认虚析构函数
    virtual void applyDamage(double value); //  虚函数，用于对角色施加伤害，在特定玩家角色会对其进行重载
    void applyBlock(int value);             // 为角色增加护盾
    void applyHeal(int value);              // 为角色增加血量
    void applyStrength(int value);          // 为角色增加力量
    void applyWeak(int value);              // 为角色增加虚弱
    void applyVulnerable(int value);        // 为角色增加易伤
    void applyMaxHP(int value);             // 为角色增加最大血量
    virtual void loseHP(int value);         // 直接扣除value点生命值
    void multiplyPoison(int value);         // 当前中毒层数乘以value
    int consumePoison();                    // 清除当前角色的中毒层数，并返回清楚之前的中毒层数
    const std::string& getName() const;     // 获取当前对象的中文名称
    const std::string& getAsset() const;    // 获取当前对象的资源路径
    int getStrength() const;                // 获取当前对象的力量值
    int getWeak() const;                    // 获取当前对象的虚弱层数
    bool isAlive() const;                   // 获取当前角色是否存活
    int getMaxHP() const;                   // 获取当前角色最大血量
    virtual int getPoisonBonus() const;     // 虚函数，获取角色施加中毒时的额外层数，默认返回0
    void applyPoison(int value);            // 对当前角色施加value点中毒
    int getCurrentHP() const;               // 获取角色当前血量
    void clearBlock();
    void resetBattleStatus();
    void decayStatus();
    void settlePoison();
    int getId() const;
    int getBlock() const;
    int getPoison() const;
    int getVulnerable() const;
};
} // namespace game::core

#endif // CHARACTER_H
