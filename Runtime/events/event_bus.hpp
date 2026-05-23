#pragma once

#include <algorithm>

#include "event.hpp"

namespace Klein {

using ListenerID = uint64_t;

#define BIND_FN(x) std::bind(&x, this, std::placeholders::_1)

struct EventListener {
    ListenerID                          id;
    std::function<void(const Event&)>   callback;
};

template <typename E>
concept EventT = std::derived_from<E, Event>;

class EventBus {

public:
    static EventBus& Get()
    {
        static EventBus instance;
        return instance;
    }

    K_DISABLE_COPY(EventBus)

    template <EventT E>
    ListenerID add_listener(std::function<void(const E&)> callback)
    {
        // callback_type-erasured: since EventT is not the same as Event even though it derives
        // from the same class, we need type erasure to make this function act like it accepts Event
        // so it can be pushed into the vector.
        auto callback_te = [callback](const Event& event) {
            callback(static_cast<const E&>(event));
        };

        EventListener listener;
        listener.id = generate_id();
        listener.callback = callback_te;

        EventType type = E::get_static_type();
        m_listeners[type].push_back(listener);

        return listener.id;
    }

    void emit(const Event& event)
    {
        EventType type = event.get_type();

        auto iter = m_listeners.find(type);

        // .end() because unordered_map returns an iterator to the map's end if no value is found
        if (iter == m_listeners.end()) return;

        for (auto& listener : iter->second) {
            listener.callback(event);
        }
    }

    void remove_listener(ListenerID id)
    {
        for (auto& [type, listeners] : m_listeners) {

            auto it = std::remove_if(listeners.begin(), listeners.end(),
                [id](const EventListener& l) {
                    return l.id == id;
                });

            if (it != listeners.end()) {
                listeners.erase(it, listeners.end());
                return;
            }
        }
    }

private:
    static ListenerID generate_id()
    {
        static ListenerID id_num = 0;
        return ++id_num;
    }

private:
    EventBus(){}

    std::unordered_map<EventType, std::vector<EventListener>> m_listeners;
};

}
