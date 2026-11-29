import std;

import audio_processor;
import audio_device;

int main() { // NOLINT
  using namespace std::chrono_literals;

  stompd::core::audio_device_config config{};
  stompd::core::passthrough         proc;
  auto                              device = stompd::core::audio_device::open("hw:Loopback,0", config);
  if (device) {
    std::jthread audio{[&](const std::stop_token& stop) { const auto result = device->run(stop, proc); }};
    std::this_thread::sleep_for(4s);
  } else {
    std::println("{}", device.error().err_msg);
  }
}