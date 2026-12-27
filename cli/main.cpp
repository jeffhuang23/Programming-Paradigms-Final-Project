// main.cpp

// AI 辅助开发说明：
// 本文件由开发者主导整体架构设计、程序流程设计、测试机制设计
// 及各功能模块的实现与整合，并非由 AI 直接生成的完整源文件。
//
// 开发过程中使用 ChatGPT 作为辅助编程工具，主要用于：
// 1. 重复性、模板化代码的辅助生成，如状态显示、菜单输出等。
// 2. 常规交互逻辑及局部测试功能的辅助实现。
// 3. C++ 代码审查及错误修复建议。
//
// 整体实现方案、模块组织、测试策略及 Core 接口调用方式
// 由开发者主导确定。AI 提供的代码片段经开发者选择、调整及整合。
//
// AI 辅助开发对话记录（所有ai生成代码并未完全复制粘贴，均根据实际情况进行整合修改）
// https://chatgpt.com/s/t_6b12bdcd840c81918e478409547762fc
// https://chatgpt.com/s/t_6b12bdf525548191a0f9e9d92e132b53
// https://chatgpt.com/s/t_6b12be0fc1e88191ae26c258daa193d1
// https://chatgpt.com/s/t_6b12be1c86548191b56f5608fcca2e51

#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <ostream>
#include <random>
#include <string>
#include <vector>

#include "adventure/Adventure.h"
#include "data/GameDatabase.h"
#include "entity/Character.h"
#include "player/Mage.h"
#include "player/Silent.h"
#include "player/Watcher.h"
#include "utils/Random.h"

using namespace std;
using namespace game::core;
using game::core::random::engine;

void showCharacter(const Character& character) {
    cout << character.getName()
         << " HP: " << character.getCurrentHP()
         << "/" << character.getMaxHP()
         << " 护盾: " << character.getBlock()
         << " 力量: " << character.getStrength()
         << " 虚弱: " << character.getWeak()
         << " 易伤: " << character.getVulnerable()
         << " 中毒: " << character.getPoison()
         << endl;
}

void showEffect(const Effect& effect) {
    switch (effect.getType()) {
    case EffectType::DAMAGE:
        cout << "伤害";
        break;
    case EffectType::BLOCK:
        cout << "护盾";
        break;
    case EffectType::HEAL:
        cout << "治疗";
        break;
    case EffectType::STRENGTH:
        cout << "力量";
        break;
    case EffectType::WEAK:
        cout << "虚弱";
        break;
    case EffectType::VULNERABLE:
        cout << "易伤";
        break;
    case EffectType::POISON:
        cout << "中毒";
        break;
    case EffectType::REDUCE_ENERGY:
        cout << "减少能量";
        break;
    default:
        cout << "Effect(" << static_cast<int>(effect.getType()) << ")";
        break;
    }
    cout << " " << effect.getValue();
    if (effect.getRepeat() == RepeatType::TRIPLE) {
        cout << " x3";
    }
    cout << "; ";
}

void checkValue(ostream& logfile, const string& name, int actual) {
    cout << "请计算 " << name << " 的预期值: ";
    int expected;
    if (!(cin >> expected)) {
        return;
    }
    while (expected != actual) {
        cout << "预期值: " << expected << " 实际值: " << actual << endl;
        cout << "1. 确认存在Bug\n2. 重新计算\n请选择: ";
        int choice;
        if (!(cin >> choice)) {
            return;
        }
        assert(choice == 1 || choice == 2);
        if (choice == 1) {
            break;
        }
        else if (choice == 2) {
            cout << "请输入预期值: ";
            if (!(cin >> expected)) {
                return;
            }
        }
    }
    logfile << "expect " << name << " " << expected << endl;
    if (expected == actual) {
        cout << "[PASS]" << endl;
    }
    else {
        cout << "[FAIL]" << endl;
        logfile << "# FAIL: actual " << actual << endl;
    }
}

int main(int argc, char* argv[]) {
    uniform_int_distribution<int> dist(0, 10000);
    if (argc != 2) {
        cerr << "需要输出log文件名" << endl;
        return 0;
    }
    ofstream logfile(argv[1]);
    if (!logfile) {
        cerr << "无法创建日志文件" << endl;
        return 1;
    }
    int seed = dist(engine);
    logfile << "seed " << seed << endl;
    engine.seed(seed);
    GameDatabase database;

    cout << "输入玩家id: ";
    int id;
    cin >> id;
    assert(id >= 1 && id <= 4);
    logfile << "player " << id << endl;
    Adventure adventure(database, id);
    mt19937 checkEngine(random_device{}());
    bernoulli_distribution checkDist(0.15);
    while (adventure.getState() != AdventureState::WIN && adventure.getState() != AdventureState::LOSE) {
        switch (adventure.getState()) {
        case AdventureState::MAP: {
            auto nodes = adventure.getAvailableNodes();
            cout << "选择下一步节点：" << endl
                 << "下一步可选节点列表：";
            sort(nodes.begin(), nodes.end());
            for (auto node : nodes) {
                cout << node << " ";
            }
            cout << endl
                 << "请选择: ";
            int inputNode;
            cin >> inputNode;
            assert(find(nodes.begin(), nodes.end(), inputNode) != nodes.end());
            logfile << "node " << inputNode << endl;
            adventure.selectNode(inputNode);
            break;
        }
        case AdventureState::BATTLE: {
            const auto* battle = adventure.getBattle();
            const auto& enemies = battle->getEnemies();
            const auto& player = adventure.getPlayer();
            const auto& hand = player.getHand();
            cout << "\n\n";
            cout << "Round " << battle->getRound() << endl;
            showCharacter(player);
            cout << "能量: " << player.getEnergy() << " 攻击次数: " << player.getAttackTimes() << " 下回合能量惩罚: " << player.getNextEnergyPenalty() << endl;
            if (const auto* silent = dynamic_cast<const Silent*>(&player)) {
                cout << "无限刀刃: " << silent->getInfiniteBlade() << endl;
            }
            else if (const auto* mage = dynamic_cast<const Mage*>(&player)) {
                cout << "元素印记: ";
                for (auto mark : mage->getMarks()) {
                    cout << (mark == MarkType::LIGHTNING ? "闪电" : "冰霜") << " ";
                }
                cout << "\n闪电凝结: " << mage->getStaticDischarge() << endl;
            }
            else if (const auto* watcher = dynamic_cast<const Watcher*>(&player)) {
                cout << "当前姿态: ";
                switch (watcher->getStatus()) {
                case WatcherStatus::NEUTRAL:
                    cout << "平静态";
                    break;
                case WatcherStatus::ANGRY:
                    cout << "愤怒态";
                    break;
                case WatcherStatus::CALM:
                    cout << "宁静态";
                    break;
                }
                cout << " 姿态切换次数: " << watcher->getStatusChangeTime() << endl;
            }
            cout << "\n----- 敌人 -----" << endl;
            for (size_t i = 0; i < enemies.size(); ++i) {
                const auto& enemy = enemies[i];
                cout << "[" << i << "] ";
                showCharacter(enemy);
                if (!enemy.isAlive()) {
                    cout << "已死亡" << endl;
                    continue;
                }
                cout << "狂暴: " << (enemy.isEnraged() ? "是" : "否") << endl;
                cout << "行动意图: ";
                for (const auto& effect : enemy.getCurrentAction()) {
                    showEffect(effect);
                }
                cout << endl;
            }
            cout << "\n----- 手牌 -----" << endl;
            for (size_t i = 0; i < hand.size(); ++i) {
                const auto& card = hand[i];
                cout << "[" << i << "] " << card.getName();
                if (card.isUpgraded()) {
                    cout << "+";
                }
                cout << " (";
                if (card.getCostType() == CostType::ALL_ENERGY) {
                    cout << "X";
                }
                else {
                    cout << card.getCost();
                }
                cout << ") " << card.getDescription();
                if (card.shouldExhaust()) {
                    cout << " [消耗]";
                }
                cout << endl;
            }
            cout << "\n抽牌堆: " << player.getDrawPileSize() << " 弃牌堆: " << player.getDiscardPileSize() << " 待弃牌: " << player.getPendingDiscardCount() << endl;
            cout << "\n请选择操作：\n1. 出牌\n2. 弃牌\n3. 结束回合\n4. 查看永久牌组\n5. 查看遗物\n0. 退出游戏\n请选择: ";
            int command;
            if (!(cin >> command)) {
                return 1;
            }
            bool result;
            int targetIndex = -1;
            if (command == 1) {
                int cardIndex;
                cout << "手牌下标: ";
                cin >> cardIndex;
                cout << "敌人下标(-1表示无目标): ";
                cin >> targetIndex;
                logfile << "play " << cardIndex << " " << targetIndex << endl;
                result = adventure.playCard(cardIndex, targetIndex);
            }
            else if (command == 2) {
                int cardIndex;
                cout << "弃牌下标: ";
                cin >> cardIndex;
                logfile << "discard " << cardIndex << endl;
                result = adventure.discardCard(cardIndex);
            }
            else if (command == 3) {
                logfile << "end" << endl;
                result = adventure.endTurn();
            }
            else if (command == 4) {
                cout << "\n----- 永久牌组 -----" << endl;
                for (const auto& card : player.getMasterDeck()) {
                    cout << card.getName() << (card.isUpgraded() ? "+" : "") << " " << card.getDescription() << endl;
                }
                break;
            }
            else if (command == 5) {
                cout << "\n----- 遗物 -----" << endl;
                for (const auto& relic : player.getRelics()) {
                    cout << relic.getName() << ": " << relic.getDescription() << endl;
                }
                break;
            }
            else if (command == 0) {
                cout << "提前退出不计入完整测试次数，确认退出？(y/n): ";
                char choice;
                cin >> choice;
                if (choice == 'y') {
                    logfile << "# ABORTED" << endl;
                    return 0;
                }
                break;
            }
            else {
                cout << "未知指令" << endl;
                break;
            }
            cout << (result ? "操作成功" : "操作失败") << endl;
            logfile << "# result " << result << endl;
            if (result && checkDist(checkEngine)) {
                cout << "\n===== 随机测试检查 =====" << endl;
                const auto& currentPlayer = adventure.getPlayer();
                if (command == 1) {
                    const auto* currentBattle = adventure.getBattle();
                    if (currentBattle != nullptr && targetIndex >= 0 &&
                        static_cast<size_t>(targetIndex) < currentBattle->getEnemies().size()) {
                        checkValue(logfile, "enemy_hp " + to_string(targetIndex), currentBattle->getEnemies().at(targetIndex).getCurrentHP());
                    }
                    else {
                        checkValue(logfile, "energy", currentPlayer.getEnergy());
                    }
                }
                else if (command == 2) {
                    checkValue(logfile, "hand_size", currentPlayer.getHand().size());
                }
                else if (command == 3) {
                    checkValue(logfile, "player_hp", currentPlayer.getCurrentHP());
                }
            }
            break;
        }
        case AdventureState::EVENT: {
            const auto* event = adventure.getEvent();
            const auto& options = event->getOptions();
            const auto& player = adventure.getPlayer();
            showCharacter(player);
            cout << "永久牌组数量: " << player.getMasterDeck().size() << endl;
            cout << "遗物数量: " << player.getRelics().size() << endl;
            int upgradedCount = 0;
            for (const auto& card : player.getMasterDeck()) {
                if (card.isUpgraded()) {
                    ++upgradedCount;
                }
            }
            cout << "已升级卡牌数量: " << upgradedCount << endl;
            cout << "\n----- 事件 -----" << endl;
            cout << event->getName() << endl;
            cout << event->getDescription() << endl;
            cout << "请选择事件选项：" << endl;
            for (size_t i = 0; i < options.size(); ++i) {
                cout << "[" << i << "] " << options[i].getName() << endl;
            }
            cout << "请选择: ";
            int id;
            if (!(cin >> id)) {
                return 1;
            }
            assert(id >= 0 && id < static_cast<int>(options.size()));
            int cardIndex = -1;
            bool needCard = false;
            bool needUpgrade = false;
            for (const auto& effect : options[id].getEffects()) {
                if (effect.getType() == EffectType::REMOVE_CARDS) {
                    needCard = true;
                }
                else if (effect.getType() == EffectType::UPGRADE_SELECTED_CARD) {
                    needCard = true;
                    needUpgrade = true;
                }
            }
            if (needCard) {
                const auto& deck = adventure.getPlayer().getMasterDeck();
                cout << "\n请选择卡牌：" << endl;
                for (size_t i = 0; i < deck.size(); ++i) {
                    const auto& card = deck[i];
                    if (needUpgrade && !card.canUpgrade()) {
                        continue;
                    }
                    cout << "[" << i << "] " << card.getName() << (card.isUpgraded() ? "+" : "") << " " << card.getDescription() << endl;
                }
                cout << "卡牌下标: ";
                if (!(cin >> cardIndex)) {
                    return 1;
                }
                assert(cardIndex >= 0 && cardIndex < static_cast<int>(deck.size()));
                assert(!needUpgrade || deck[cardIndex].canUpgrade());
            }
            vector<EffectType> types;
            for (const auto& effect : options[id].getEffects()) {
                types.push_back(effect.getType());
            }
            logfile << "option " << id << " " << cardIndex << endl;
            adventure.selectOption(id, cardIndex);
            for (auto type : types) {
                switch (type) {
                case EffectType::DAMAGE:
                case EffectType::HEAL:
                case EffectType::HEAL_PROPORTION:
                    checkValue(logfile, "player_hp", player.getCurrentHP());
                    break;
                case EffectType::RANDOM_RELIC:
                    checkValue(logfile, "relic_count", player.getRelics().size());
                    break;
                case EffectType::REMOVE_CARDS:
                case EffectType::RANDOM_CARDS:
                    checkValue(logfile, "deck_size", player.getMasterDeck().size());
                    break;
                case EffectType::ADD_MAX_HP:
                    checkValue(logfile, "max_hp", player.getMaxHP());
                    break;
                case EffectType::UPGRADE_RANDOM_CARD:
                case EffectType::UPGRADE_SELECTED_CARD: {
                    int count = 0;
                    for (const auto& card : player.getMasterDeck()) {
                        if (card.isUpgraded()) {
                            ++count;
                        }
                    }
                    checkValue(logfile, "upgraded_count", count);
                    break;
                }
                default:
                    break;
                }
            }
            break;
        }

        case AdventureState::REWARD: {
            auto rewardCards = adventure.getRewardCards();
            cout << "\n----- 卡牌奖励 -----" << endl;
            for (size_t i = 0; i < rewardCards.size(); ++i) {
                const auto& card = database.getCardDefinition(rewardCards[i]);
                cout << "[" << i << "] " << card.name << " (" << card.cost << ") " << card.description << endl;
            }
            cout << "[-1] 跳过奖励\n请选择: ";
            cout.flush();
            int option;
            cin >> option;
            assert(option >= -1 && option < static_cast<int>(rewardCards.size()));
            if (option == -1) {
                logfile << "skip" << endl;
                adventure.skipReward();
            }
            else {
                logfile << "reward " << option << endl;
                adventure.selectReward(option);
            }
            break;
        }
        default:
            break;
        }
    }
    logfile << "expect state" << (adventure.getState() == AdventureState::WIN ? "win" : "lose") << endl;
    cout << "完成游戏测试！冒险" << (adventure.getState() == AdventureState::WIN ? "胜利" : "失败") << endl;
    if (checkDist(checkEngine)) {
        checkValue(logfile, "deck_size", adventure.getPlayer().getMasterDeck().size());
    }
    return 0;
}
