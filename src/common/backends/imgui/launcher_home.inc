// recomp_launcher_home.h, included by launcher_imgui.cpp for its static helpers.

static std::string home_rom_problem(const LauncherModel* m) {
    if (!m->rom_present || launcher_model_can_launch(m)) return {};
    if (m->rom_detail[0]) return m->rom_detail;
    char headline[128];
    launcher_model_rom_headline(m, headline, sizeof headline);
    return headline;
}

static void draw_home(LauncherModel* m, const LauncherTheme& th, const LauncherPlatform* p,
                      LauncherModCommitJob& job, bool closing) {
    const auto progress = job.status();
    const std::string problem = home_rom_problem(m);
    const char* save_path = launcher_model_native_save_path(m);
    RecompLauncherHomeState state{};
    state.width = static_cast<float>(p->logical_w);
    state.height = static_cast<float>(p->logical_h);
    state.rom_ok = launcher_model_can_launch(m);
    state.rom_file = m->rom_present ? m->rom_file : "";
    state.rom_problem = problem.c_str();
    state.save_path = save_path ? save_path : "";
    state.save_note = m->sram_status;
    state.error = m->launch_error;
    // The click is announced a few frames before the work starts.
    state.working = job.pending() || launcher_model_launch_announced(m);
    // Until the work starts, the job still holds the state of the last one.
    state.cancelling = job.pending() && (job.cancelled() || closing);
    state.progress = job.pending() ? progress.fraction : -1.0f;
    state.progress_text = job.pending() ? progress.text.data() : "";

    RecompLauncherHomeActions actions;
    s_home->draw(state, actions);
    draw_standalone_builtin_rom_picker(m, th);    // for systems without a file dialog
    if (job.pending()) {
        if (actions.cancel) job.request_cancel();
        return;
    }
    if (actions.browse_rom) {
        m->launch_error[0] = '\0';
        lobby_pick_game_rom(m);
    }
    if (actions.import_save)
        ui_pick_file(m, "Import a save", {"*.srm", "*.sav"}, "Battery save (.srm .sav)",
                     [m](const char* path) { if (path) launcher_model_import_sram(m, path); });
    if (actions.open_logs && m->logs_dir) open_logs(m);
    if (actions.reset_settings && m->can_reset_settings) m->action = LNG_ACTION_RESET_SETTINGS;
    if (actions.play) {
        m->launch_error[0] = '\0';
        press_play(m);
    }
}

// Lets the controller navigate, also while the launch work runs. A home screen moves with the
// left stick too: it counts once seen at rest, which a stick wedged at its limit never is.
static void home_arm_pad(const SDL_Event& ev) {
    static bool rested = false;
    if (!s_home) return;
    if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) s_pad_nav_armed = true;
    if (ev.type != SDL_EVENT_GAMEPAD_AXIS_MOTION || LNG_EVGAXIS(ev) > 1) return;
    const int value = LNG_EVGAXISVAL(ev);
    if (value > -8000 && value < 8000) rested = true;
    else if (rested && (value < -16000 || value > 16000)) s_pad_nav_armed = true;
}

// A file dropped on the window: the game's ROM.
static bool home_take_dropped_file(LauncherModel* m, const std::string& path) {
    if (!s_home || path.empty()) return false;
    m->launch_error[0] = '\0';
    launcher_model_set_rom(m, path.c_str());
    return true;
}
