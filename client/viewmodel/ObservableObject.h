// ObservableObject.h

#ifndef OBSERVABLE_OBJECT_H
#define OBSERVABLE_OBJECT_H

#include <functional>
#include <utility>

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

#endif // OBSERVABLE_OBJECT_H
