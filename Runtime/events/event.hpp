#pragma once

namespace Klein {

using EventTypeID = uint32_t;

#define NEW_EVENT(event_name) class event_name : public BaseEvent<event_name>

inline EventTypeID register_new_event_type() {
    static EventTypeID internal_id = 0;
    return internal_id++;
}

template <typename T>
inline EventTypeID get_event_type_id() {
    static const EventTypeID type_id = register_new_event_type();
    return type_id;
}

class Event {
public:
    virtual ~Event() = default;

    virtual EventTypeID get_type_id() const = 0;
    virtual const char* get_name() const = 0;

    /*mutable*/ bool handled{false};
};

template <typename Derived>
class BaseEvent : public Event {
public:
    EventTypeID get_type_id() const override {
        return get_event_type_id<Derived>();
    }

    const char* get_name() const override {
        return typeid(Derived).name();
    }
};

}
