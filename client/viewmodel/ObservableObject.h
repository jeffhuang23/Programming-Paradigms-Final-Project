// ObservableObject.h
// 开发者已将 ObservableViewModel 改名为 ObservableObject，Codex 同步文件名、头文件保护宏及引用（AI-010）。

#ifndef OBSERVABLE_OBJECT_H
#define OBSERVABLE_OBJECT_H

#include <utility>
#include <functional>

namespace game::client {
class ObservableObject {
private:
    std::function<void()> onChange;

protected:
    void notifyChange() {
        if (onChange) {
            onChange();
        }
    }

public:
    virtual ~ObservableObject() = default;
    void setOnChange(std::function<void()> callback) {
        onChange = std::move(callback);
    }
};
} // namespace game::client

#endif
