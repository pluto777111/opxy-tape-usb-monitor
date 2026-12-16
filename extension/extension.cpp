#include <opxy/extension.hpp>
#include <opxy/live_input.hpp>

namespace opxy { namespace extensions { namespace usb_monitor {

extern constexpr Hooks hooks = {};
constexpr const char* channels[] = {"Off", "Stereo", "Left", "Right"};
constexpr const char* levels[] = {"-24 dB", "-18 dB", "-12 dB", "-6 dB", "0 dB"};
extern constexpr live_input::Controls input_controls = {{
    {"USB Monitor", channels, 4, 0}, {"USB Level", levels, 5, 2},
    {"USB Tape", channels, 4, 0}, {"Tape Level", levels, 5, 4}
}, "M1: Monitor", "M1: Level"};

void reset_input() {}
void process_input(i32*) {}
void prepare_input(const live_input::Parameters&) {}

}}}
