#pragma once
#include <memory>
#include "services/audio-control/abstract-audio-control.hpp"
#include "services/audio-control/macos/coreaudio-audio-control.hpp"

class AudioControlService {
public:
  AbstractAudioControl *provider() const { return m_backend.get(); }
  bool available() const { return m_backend->id() != "dummy"; }

  AudioControlService() {
    m_backend = std::make_unique<CoreAudioControl>();
  }

private:
  std::unique_ptr<AbstractAudioControl> m_backend;
};
