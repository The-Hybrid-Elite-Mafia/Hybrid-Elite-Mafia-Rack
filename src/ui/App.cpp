#include "ui/App.hpp"

#ifdef HEM_BUILD_UI

#include "ui/ControlInput.hpp"
#include "ui/HitTest.hpp"
#include "ui/Theme.hpp"
#include "audio/AudioIo.hpp"
#include "audio/MiniaudioBackend.hpp"
#include "project/ProjectCommands.hpp"

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#ifdef _WIN32
#  include <windows.h>
#endif
#include <GL/gl.h>

#include <algorithm>
#include <cstdio>

namespace hem::ui {

struct App::Impl {
    GLFWwindow*                 window = nullptr;
    unsigned int                tex    = 0;
    hem::ui::ParamBus           bus;
    std::unique_ptr<hem::ui::EngineGlue> glue;
    std::unique_ptr<hem::ui::Renderer>   renderer;
    hem::ui::PixelBuffer        fb;
    hem::ui::Tab                currentTab = hem::ui::Tab::ArrangeRiffLab;
    std::unique_ptr<hem::audio::AudioIo> io;
    std::unique_ptr<hem::audio::MiniaudioBackend> backend;
    hem::ui::ControlInput       input{bus};
    bool                        prevMouseDown = false;
    bool                        prevRightDown = false;
    double                      scrollNotches = 0.0;   // from the GLFW scroll callback
    std::string                 projectDir   = "./projects";
    std::string                 statusLine;
};

App::App(std::string faceplatesRoot)
    : impl_(std::make_unique<Impl>()), facesDir_(std::move(faceplatesRoot)) {}

App::~App() {
    if (impl_->backend) impl_->backend->stop();
    if (impl_->tex)     glDeleteTextures(1, &impl_->tex);
    if (impl_->window) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(impl_->window);
        glfwTerminate();
    }
}

bool App::init() {
    if (!glfwInit()) return false;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
#if defined(__APPLE__)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    impl_->window = glfwCreateWindow(
        hem::ui::kCanvasWidth, hem::ui::kCanvasHeight,
        "Hybrid Elite Mafia -- RiffForge Studio", nullptr, nullptr);
    if (!impl_->window) { glfwTerminate(); return false; }
    glfwMakeContextCurrent(impl_->window);
    glfwSwapInterval(1);

    // Installed before ImGui's backend, which chains to it.
    glfwSetWindowUserPointer(impl_->window, impl_.get());
    glfwSetScrollCallback(impl_->window, [](GLFWwindow* w, double, double dy) {
        if (auto* self = static_cast<Impl*>(glfwGetWindowUserPointer(w)))
            self->scrollNotches += dy;
    });

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(impl_->window, true);
    ImGui_ImplOpenGL3_Init("#version 150");

    impl_->glue      = std::make_unique<hem::ui::EngineGlue>(48000.0);
    impl_->renderer  = std::make_unique<hem::ui::Renderer>(facesDir_);
    impl_->renderer->ensureAssetsLoaded();
    impl_->fb.resize(hem::ui::kCanvasWidth, hem::ui::kCanvasHeight);

    impl_->io      = std::make_unique<hem::audio::AudioIo>(
        48000.0, 512, *impl_->glue, impl_->bus);
    impl_->backend = std::make_unique<hem::audio::MiniaudioBackend>(*impl_->io);
    if (!impl_->backend->start()) {
        std::fprintf(stderr, "[App] audio start failed: %s (silent mode)\n",
                     impl_->backend->lastError().c_str());
    }

    glGenTextures(1, &impl_->tex);
    glBindTexture(GL_TEXTURE_2D, impl_->tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return true;
}

int App::run() {
    if (!impl_->window) return 1;
    while (!quit_ && !glfwWindowShouldClose(impl_->window)) {
        glfwPollEvents();

        // UI-side sync
        impl_->glue->sync(impl_->bus);

        // Top-strip file ops: BOUNCE MASTER / SAVE / OPEN / NEW / IMPORT.
        auto cmd = hem::project::dispatchFileCommands(
            *impl_->glue, impl_->bus, impl_->projectDir);
        if (!cmd.empty()) impl_->statusLine = std::move(cmd);

        // Auto-commit live take on REC -> any-other-state transition.
        if (impl_->io) {
            const auto now = impl_->glue->transport().state();
            const int target = impl_->glue->timeline().numTracks() > 0
                             ? impl_->glue->timeline().numTracks() - 1 : 0;
            const auto n = impl_->io->capture().onTransportEdge(
                now, impl_->glue->timeline(), target);
            if (n > 0) impl_->statusLine =
                "[REC] Committed take (" + std::to_string(n) + " frames) to track "
                + std::to_string(target);
        }

        // Paint the current tab into the pixel buffer.
        impl_->renderer->paintTab(impl_->currentTab, impl_->bus, impl_->fb);

        // Upload to texture.
        glBindTexture(GL_TEXTURE_2D, impl_->tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                     impl_->fb.width(), impl_->fb.height(),
                     0, GL_RGBA, GL_UNSIGNED_BYTE, impl_->fb.data());

        // Mouse input -> HitTest -> ParamBus
        double mx, my;
        glfwGetCursorPos(impl_->window, &mx, &my);
        int winW, winH;
        glfwGetFramebufferSize(impl_->window, &winW, &winH);
        const double cx = mx * static_cast<double>(hem::ui::kCanvasWidth) /
                           static_cast<double>(winW ? winW : 1);
        const double cy = my * static_cast<double>(hem::ui::kCanvasHeight) /
                           static_cast<double>(winH ? winH : 1);
        const bool down = glfwGetMouseButton(impl_->window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        const bool rdown = glfwGetMouseButton(impl_->window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
        hem::ui::PointerMods mods;
        mods.fine = glfwGetKey(impl_->window, GLFW_KEY_LEFT_SHIFT)  == GLFW_PRESS ||
                    glfwGetKey(impl_->window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;
        if (down && !impl_->prevMouseDown) {
            impl_->input.press(impl_->currentTab, cx, cy, mods);
        } else if (down) {
            impl_->input.move(cx, cy, mods);
        } else if (impl_->prevMouseDown) {
            impl_->input.release();
        }
        // Right-click resets a knob/fader/slider to its default.
        if (rdown && !impl_->prevRightDown)
            impl_->input.resetToDefault(impl_->currentTab, cx, cy);
        if (impl_->scrollNotches != 0.0) {
            impl_->input.wheel(impl_->currentTab, cx, cy, impl_->scrollNotches, mods);
            impl_->scrollNotches = 0.0;
        }
        impl_->prevMouseDown  = down;
        impl_->prevRightDown  = rdown;

        // Draw: ImGui frame with the texture stretched over the viewport,
        // plus a thin status strip overlay.
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(static_cast<float>(winW),
                                        static_cast<float>(winH)));
        ImGui::Begin("##hem_canvas", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove     | ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoInputs);
        ImGui::GetWindowDrawList()->AddImage(
            static_cast<ImTextureID>(impl_->tex),
            ImVec2(0, 0),
            ImVec2(static_cast<float>(winW), static_cast<float>(winH)));
        ImGui::End();

        // Tab-switch bar.
        ImGui::SetNextWindowPos(ImVec2(10, 10));
        ImGui::SetNextWindowBgAlpha(0.35f);
        ImGui::Begin("Tabs", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize |
                     ImGuiWindowFlags_NoMove);
        const char* names[] = {"Arrange", "Mixer", "Instrument", "Beat", "ACE-Step"};
        const hem::ui::Tab all[] = {
            hem::ui::Tab::ArrangeRiffLab, hem::ui::Tab::ConsoleMixer,
            hem::ui::Tab::InstrumentForge, hem::ui::Tab::BeatPianoRoll,
            hem::ui::Tab::AceStepStudio};
        for (int i = 0; i < 5; ++i) {
            if (i > 0) ImGui::SameLine();
            if (ImGui::Button(names[i])) impl_->currentTab = all[i];
        }
        ImGui::End();

        // Status strip.
        if (!impl_->statusLine.empty()) {
            ImGui::SetNextWindowPos(
                ImVec2(10.0f, static_cast<float>(winH) - 40.0f));
            ImGui::SetNextWindowBgAlpha(0.6f);
            ImGui::Begin("Status", nullptr,
                         ImGuiWindowFlags_NoTitleBar |
                         ImGuiWindowFlags_AlwaysAutoResize |
                         ImGuiWindowFlags_NoMove);
            ImGui::TextUnformatted(impl_->statusLine.c_str());
            ImGui::End();
        }

        ImGui::Render();
        glViewport(0, 0, winW, winH);
        glClearColor(0.04f, 0.05f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(impl_->window);
    }
    return 0;
}

} // namespace hem::ui

#endif  // HEM_BUILD_UI
