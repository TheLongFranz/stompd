#include <csignal>
#include <cstdio>
#include <pthread.h>
#include <sched.h>
#include <sys/mman.h>
#include <unistd.h>

import std;
import audio_processor;
import audio_device;

namespace {
  constexpr int max_priority{99};
  constexpr int audio_priority{85};

  template<int Priority>
  concept priority_is_in_range = Priority >= 1 && Priority <= max_priority;

  template<int Priority>
    requires(priority_is_in_range<Priority>)
  auto make_current_thread_realtime() -> int {
    const struct sched_param param{.sched_priority = Priority};
    return pthread_setschedparam(pthread_self(), SCHED_FIFO, &param);
  }
} // namespace

int main() {
  using namespace std::chrono_literals;

  std::atomic<int> rt_failed{};

  sigset_t stop_signals;
  sigemptyset(&stop_signals);
  sigaddset(&stop_signals, SIGINT);
  sigaddset(&stop_signals, SIGTERM);
  pthread_sigmask(SIG_BLOCK, &stop_signals, nullptr);

  stompd::core::audio_stats         stats;
  stompd::core::audio_device_config config{};
  stompd::core::passthrough         proc;
  auto                              device = stompd::core::audio_device::open("hw:ToneX", config);

  if (!device) {
    return 1;
  }

  stompd::core::alsa_result result{};

  {
    mlockall(MCL_CURRENT | MCL_FUTURE); // could fail
    std::jthread audio{[&](const std::stop_token& stop) {
      if (const int err = make_current_thread_realtime<audio_priority>() != 0) {
        rt_failed.store(err, std::memory_order_relaxed);
      }

      result = device->run(stop, proc, stats);
      if (!stop.stop_requested()) {
        // Audio thread died on its own: wake main so the process exits and systemd sees the failure.
        kill(getpid(), SIGTERM);
      }
    }};

    if (const int err = rt_failed.load(std::memory_order_relaxed); err != 0) {
      std::fprintf(stderr, "warning: audio thread not realtime: %s\n", std::generic_category().message(err).c_str()); // NOLINT
    }

    int sig{};
    sigwait(&stop_signals, &sig);
  }

  if (!result.has_value()) {
    return 1;
  }
}
