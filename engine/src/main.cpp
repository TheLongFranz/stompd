#include <csignal>
#include <cstdio>
#include <unistd.h>

import std;
import audio_processor;
import audio_device;

int main() { // NOLINT
  using namespace std::chrono_literals;

  sigset_t stop_signals;
  sigemptyset(&stop_signals);
  sigaddset(&stop_signals, SIGINT);
  sigaddset(&stop_signals, SIGTERM);
  pthread_sigmask(SIG_BLOCK, &stop_signals, nullptr);

  stompd::core::audio_device_config config{.channel_count = 2, .sample_rate = 44'100, .period_size = 256, .buffer_size = 1024}; // NOLINT
  stompd::core::passthrough         proc;                                                                                       // NOLINT
  auto                              device = stompd::core::audio_device::open("hw:ToneX", config);
  if (!device) {
    std::println(stderr, "failed to open device: {}", device.error().err_msg);
    return 1;
  }

  stompd::core::alsa_result result{};
  {
    std::jthread audio_one{[&](const std::stop_token& stop) {
      result = device->run(stop, proc);
      if (!stop.stop_requested()) {
        // Audio thread died on its own: wake main so the process exits and systemd sees the failure.
        kill(getpid(), SIGTERM);
      }
    }};
    int          sig{};
    sigwait(&stop_signals, &sig);
  }

  if (!result.has_value()) {
    std::println(stderr, "audio thread failed: {}", result.error().err_msg);
    return 1;
  }
}