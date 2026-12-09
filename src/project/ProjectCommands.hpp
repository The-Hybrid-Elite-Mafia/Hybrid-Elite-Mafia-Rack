#pragma once

#include <string>

namespace hem::ui { class ParamBus; class EngineGlue; }

namespace hem::project {

// Consumes the top-strip file-op triggers (FileNew / FileSave / FileOpen /
// FileImportStems / FileBounceMaster) from the ParamBus and performs
// them against the live EngineGlue. Returns a short human-readable
// status line describing the last command that fired this tick, or an
// empty string if nothing fired.
//
// `projectDir` is where .hemproj and bounced WAVs land when no OS file
// dialog is available (Linux CI, Windows headless builds). The App
// layer on Windows replaces the canonical paths with ones returned by
// the native file dialog.
std::string dispatchFileCommands(hem::ui::EngineGlue& glue,
                                 hem::ui::ParamBus&   bus,
                                 const std::string&   projectDir);

} // namespace hem::project
