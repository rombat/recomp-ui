// A home screen drawn by the game with Dear ImGui, in place of the launcher's own pages.
// The launcher keeps the window, the ROM check, the launch work and the file pickers.
#ifndef RECOMP_LAUNCHER_HOME_H
#define RECOMP_LAUNCHER_HOME_H

struct RecompLauncherHomeState {
    float width, height;        // logical units
    bool rom_ok;                // the picked file can be played
    const char* rom_file;       // file name, "" when none is picked
    const char* rom_problem;    // why it can't be played, "" otherwise
    const char* save_path;      // "" when the game has none
    const char* save_note;      // result of the last save import, "" if none
    const char* error;          // why the last PLAY failed, "" otherwise
    bool working;               // launch work is running
    bool cancelling;
    float progress;             // 0 to 1, negative when unknown
    const char* progress_text;
};

// Set by draw(), done by the launcher after the frame's widgets.
struct RecompLauncherHomeActions {
    bool browse_rom = false;
    bool import_save = false;
    bool play = false;
    bool cancel = false;
    bool open_logs = false;
    bool reset_settings = false;    // at once: draw() asks for the confirmation
};

struct RecompLauncherHome {
    int width, height;                                  // window size of a first start
    void (*open)();                                     // OpenGL and ImGui are ready
    void (*add_fonts)(float density);                   // before each build of the font atlas
    void (*draw)(const RecompLauncherHomeState&, RecompLauncherHomeActions&);
    void (*close)();
};

// NULL restores the standard pages. The pointer is borrowed until then.
void recomp_launcher_set_home(const RecompLauncherHome* home);

#endif
