#pragma once

#include <algorithm>
#include <core/performance/profiler.hpp>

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

    const ProfilerDB& get_profiler_db() const { return events_profiler_db; }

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

        EventTypeID type_id = get_event_type_id<E>();
        m_listeners[type_id].push_back(listener);

        return listener.id;
    }

    void emit(const Event& event)
    {
        EventTypeID type_id = event.get_type_id();

        auto iter = m_listeners.find(type_id);

        // .end() because unordered_map returns an iterator to the map's end if no value is found
        if (iter == m_listeners.end()) return;

        for (auto& listener : iter->second) {
            listener.callback(event);
        }
    }

    template <typename E, typename... Args>
    void emit_queue(Args&&... args) {
        m_event_queue.push_back(std::make_unique<E>(std::forward<Args>(args)...));
    }

    void process_queue() {
        if (m_event_queue.empty()) return;

        std::vector<std::unique_ptr<Event>> processing_buffer;
        processing_buffer.swap(m_event_queue);

        for (const auto& event : processing_buffer) {
            emit(*event);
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

public:
    ProfilerDB events_profiler_db;

private:
    static ListenerID generate_id()
    {
        static ListenerID id_num = 0;
        return ++id_num;
    }

private:
    EventBus(){}

    std::unordered_map<EventTypeID, std::vector<EventListener>> m_listeners;
    std::vector<std::unique_ptr<Event>> m_event_queue;
};

}
