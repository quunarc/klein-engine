#pragma once

#include "events/event.hpp"

namespace Klein
{

NEW_EVENT(ImGuiUpdate) {};

class ImGuiSTM {
public:
    ImGuiSTM() {}

    void init();
    void begin();
    void update();
    void end();
    void destroy();

private:

};

}

