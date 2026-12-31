#pragma once

#include "EventPoller.hpp"

#include <algorithm>
#include <utility>
#include <vector>

namespace Engine::Event {

template <typename T>
ListenerHandle EventPoller::AddListener(std::vector<ListenerEntry<T>> &listeners, T callback)
{
    if (!callback)
        return {};

    const ListenerHandle handle { AllocateHandleId() };
    listeners.push_back(ListenerEntry<T> { handle, std::move(callback) });
    return handle;
}

template <typename T>
bool EventPoller::RemoveFromList(std::vector<ListenerEntry<T>> &listeners, ListenerHandle handle)
{
    if (!handle.IsValid())
        return false;

    const auto it = std::find_if(listeners.begin(), listeners.end(),
        [handle](const auto &entry) { return entry.handle == handle; });

    if (it == listeners.end())
        return false;

    listeners.erase(it);

    return true;
}

template <typename T, typename... Args>
void EventPoller::Emit(const std::vector<ListenerEntry<T>> &listeners, Args &&...args)
{
    const auto snapshot = listeners;
    for (const auto &entry : snapshot) {
        if (entry.callback)
            entry.callback(std::forward<Args>(args)...);
    }
}

}
