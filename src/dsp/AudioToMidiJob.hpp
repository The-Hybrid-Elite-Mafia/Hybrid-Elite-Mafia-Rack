#pragma once

#include <string>

namespace hem::dsp {

// End-to-end job used by the Arrange / Riff Lab "EXTRACT AUDIO TO MIDI"
// button: reads a mono or stereo WAV from `wavInPath`, mixes down to
// mono, runs AudioToMidi, writes a Type-0 SMF to `midiOutPath`.
// Returns true on success.
bool extractAudioFileToMidiFile(const std::string& wavInPath,
                                const std::string& midiOutPath,
                                double bpm = 120.0);

} // namespace hem::dsp
