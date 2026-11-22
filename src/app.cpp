// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#include <wx/app.h>

#include "main_widget.hpp"

class MainApp : public wxApp
{
    virtual bool OnInit();
};

IMPLEMENT_APP(MainApp)

bool MainApp::OnInit()
{
    if (!wxApp::OnInit())
        return false;

    global_cfg = NULL;
    wxString msg = wxString(_T("Warning: up to now you haven't registered the software,\n")) +
                   wxString(_T("only a reduced set of commands will be available."));
    if (global_cfg)
        delete global_cfg;
    global_cfg = new Config();
    if (!global_cfg->is_reg())
        wxMessageBox(msg, _("Not Registered"), wxICON_EXCLAMATION);

    MainFrame* frame = new MainFrame;
    frame->Show();
    return true;
}
