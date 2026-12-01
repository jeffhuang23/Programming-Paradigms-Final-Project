// Character.h

#ifndef CHARACTER
#define CHARACTER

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
    virtual ~Character() = default;             // 定义默认虚析构函数
    inline const std::string& getName() const;  // 内联函数，获取当前对象的中文名称
    inline const std::string& getAsset() const; // 内联函数，获取当前对象的资源路径
};
} // namespace game::core

#endif