// ObservableViewModel.h

#ifndef OBSERVABLE_VIEWMODEL_H
#define OBSERVABLE_VIEWMODEL_H

#include <utility>
#include <functional>

namespace game::client {
class ObservableViewModel {
private:
    std::function<void()> onChange;

protected:
    void notifyChange() {
        if (onChange) {
            onChange();
        }
    }

public:
    virtual ~ObservableViewModel() = default;
    void setOnChange(std::function<void()> callback) {
        onChange = std::move(callback);
    }
};
} // namespace game::client

#endif